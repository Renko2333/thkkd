"""Restore release metadata on a separate copy and verify the entire file for its build mode."""
import argparse
import datetime
import json
import struct
import sys
import uuid
from pathlib import Path

sys.path.insert(0, str(Path(__file__).absolute().parent))
from pdbinfo import pdb_identity
from project import (BUILDER_SHA, CONFIG_SHA, DEFAULT_ORIGINAL, ICON_SHA, ORIGINAL_ICON_SHA,
                     PUBLIC_SHA, ROOT, SOURCE_SHA, TOOL_SHA, TARGET_SHA, TARGET_SIZE,
                     Image, builder_files, check, checksum, digest, image_icon, output,
                     project, read, read_original, save, sha, sources, toolchain, verify_vcbuild, write)


UTC = datetime.datetime(2013, 6, 3, 15, 13, 7, tzinfo=datetime.timezone.utc)
PDB = uuid.UUID('dbd1487e-4d5c-4192-aa49-5f94b0b0da3d')


def describe(data, path):
    p = Image(data)
    check(p.directory(4) == (0, 0), 'Unexpected certificate')
    check(set(p.sections) == {'.text', '.rdata', '.data', '.rsrc'}, 'Unexpected section inventory')
    addr, n = p.directory(6)
    check(n == 28, 'Expected one IMAGE_DEBUG_DIRECTORY')
    d = p.raw(addr, n)
    check(p.u32(d+12) == 2, 'Expected CodeView')
    stamp = p.u32(d+4)
    check(stamp == p.u32(p.coff+4), 'COFF and debug dates differ')
    size, rva, filepos = struct.unpack_from('<III', data, d+16)
    check(p.raw(rva, size) == filepos, 'Invalid CodeView address')
    record = data[filepos:filepos+size]
    check(record[:4] == b'RSDS' and record[24:] == path.encode('utf8') + b'\0',
          'Unexpected CodeView path or format')
    age = p.u32(filepos+20)
    check(age == 1, 'Not a fresh PDB')
    guid = str(uuid.UUID(bytes_le=record[4:20]))
    fields = dict(coff_time=(p.coff+4, 4), debug_time=(d+4, 4),
                  pdb_guid=(filepos+4, 16), checksum=(p.opt+64, 4))
    _, length, at = p.sections['.rdata']
    check(at <= d and d+28 <= at+length and at <= filepos and filepos+size <= at+length,
          'Unexpected debug record location')
    check(p.opt+68 <= p.u32(p.opt+60), 'Invalid header size')
    return dict(sha256=sha(data), size=len(data), timestamp=stamp, guid=guid, age=age, path=path,
                checksum=p.u32(p.opt+64), fields=fields,
                sections={k: sha(p.section(k)) for k in p.sections})


def validate(base, cfg, *, check_edits=False):
    record = json.loads(read(base/'native.json'))
    work = base/'native'
    snapshot = sources(base/'source', cfg, exact=not check_edits)
    if check_edits:
        check(sources(ROOT, cfg, exact=False) == snapshot, 'Sources changed since compilation')
    check(record['project'] == CONFIG_SHA and record['source'] == digest(snapshot)
          and record['native_tools'] == TOOL_SHA and record['builder'] == BUILDER_SHA
          and record['game_executed'] is False, 'Unexpected build profile')
    check(sha(read(base/'inputs.json')) == record['inputs'] and
          sha(read(base/'compile.json')) == record['compile'], 'Build records changed')
    inputs = json.loads(read(base/'inputs.json'))
    mode = inputs.get('mode')
    check(mode in ('public', 'matched') and record.get('mode') == mode,
          'Missing or inconsistent build mode. Rebuild the native project.')
    check(inputs['icon'] == (ORIGINAL_ICON_SHA if mode == 'matched' else ICON_SHA),
          'Unexpected icon for build mode')
    check(inputs['tools'] == toolchain() and inputs['builder'] == builder_files()
          and project(base/'source/proj') == cfg
          and inputs['sources'] == snapshot, 'Build inputs differ')
    vcbuild = verify_vcbuild(work, record['commands'], cfg, inputs['jobs'])
    check(record.get('vcbuild') == vcbuild and record['artifacts']['game.exe'] == vcbuild['sha256'],
          'VCBuild output changed')
    compiled = json.loads(read(base/'compile.json'))
    for item, entry in zip(compiled, cfg['translation_units'], strict=True):
        check(item['name'] == entry['object'] and item['source'] == entry['source']
              and sha(read(work/item['name'])) == item['sha256'], 'Object changed')
    check(all(sha(read(work/k)) == h for k, h in record['artifacts'].items()), 'Native outputs changed')
    return record


def replay(tag, *, check_edits=False, original=None):
    cfg = project()
    base = output(tag)
    check(not any((base/name).exists() for name in ('Public', 'Release', 'identity.json')),
          'Verified output already exists')
    native = validate(base, cfg, check_edits=check_edits)
    matched = native['mode'] == 'matched'
    check(matched or original is None, 'Cannot use --original with a public native build')
    dest = base/('Release' if matched else 'Public')
    expected = TARGET_SHA if matched else PUBLIC_SHA
    if matched:
        reference = read_original(original if original is not None else DEFAULT_ORIGINAL)
    work = base/'native'
    raw = read(work/'game.exe')
    check(sha(image_icon(Image(raw))) == (ORIGINAL_ICON_SHA if matched else ICON_SHA),
          'Embedded icon differs from build mode')
    alt = cfg['pdb_path']
    src = describe(raw, alt)
    check(src['sha256'] == native['artifacts']['game.exe'], 'PE identity changed')
    check(pdb_identity(read(work/'game.pdb')) == (src['guid'], src['age']), 'Mismatched native PDB')
    data = bytearray(raw)
    stamp = int(UTC.timestamp())
    for key in ('coff_time', 'debug_time'):
        struct.pack_into('<I', data, src['fields'][key][0], stamp)
    struct.pack_into('<16s', data, src['fields']['pdb_guid'][0], PDB.bytes_le)
    intermediate = bytes(data)
    new = checksum(intermediate)
    struct.pack_into('<I', data, src['fields']['checksum'][0], new)
    final = bytes(data)
    dst = describe(final, alt)
    check(dst['checksum'] == checksum(final), 'Incorrect release checksum')
    check(dst['timestamp'] == stamp and dst['guid'] == str(PDB) and src['fields'] == dst['fields'],
          'Incorrect historical identity')
    fields = {i: key for key, (pos, length) in src['fields'].items() for i in range(pos, pos+length)}
    check(len(fields) == 28 and len(raw) == len(final), 'Unexpected layout change')
    offsets = [i for i, (a, b) in enumerate(zip(raw, final)) if a != b]
    check(all(i in fields for i in offsets), 'Non-metadata bytes changed')
    edits = [dict(offset=i, field=fields[i], before=raw[i], after=final[i]) for i in offsets]
    check(all(src['sections'][k] == dst['sections'][k] for k in ('.text', '.data', '.rsrc')),
          'Game content changed')
    check(read(work/'game.exe') == raw and sha(read(work/'game.pdb')) == native['artifacts']['game.pdb'],
          'Original local pair changed')
    check(len(final) == TARGET_SIZE and dst['sha256'] == expected,
          f"{dest.name} mismatch ({len(final)} bytes, SHA-256 {dst['sha256']}). "
          "The original native build has been preserved.")
    if matched:
        check(final == reference, 'Executable differs from the original')
    if check_edits:
        check(digest(sources(ROOT, cfg, exact=False)) == native['source'],
              'Sources changed during verification')
    path = dest/'th_kaikeidou.exe'
    write(path, final)
    save(base/'identity.json', dict(mode=native['mode'], expected_sha256=expected,
         compared_to_original=matched, raw=src, historical=dst, native_receipt=sha(read(base/'native.json')),
         source=native['source'], source_matches_pin=native['source'] == SOURCE_SHA,
         native_pdb_verified=True, historical_pdb_supplied=False, utc=UTC.isoformat(),
         checksum_api='CheckSumMappedFile', before_checksum=sha(intermediate),
         changes=edits, game_executed=False))
    print('Verified', path)
    print('Size', dst['size'], 'bytes')
    print('SHA-256', dst['sha256'])
    if check_edits:
        print('Verified SOURCE_SHA', native['source'])


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('name')
    cli.add_argument('--check-edits', action='store_true',
                     help='Check the current source tree and the complete EXE for the recorded mode')
    cli.add_argument('--original', type=Path, metavar='EXE',
                     help='Reference for a matched build (default: original/th_kaikeidou.exe)')
    opts = cli.parse_args()
    replay(opts.name, check_edits=opts.check_edits, original=opts.original)
