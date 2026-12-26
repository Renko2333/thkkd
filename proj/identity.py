"""Reissue a native build with the known release time and CodeView record on a separate copy.

Does not open a reference file. No edits to code, data, icon or manifest payloads.
The independent compare.py performs complete file acceptance.
"""
import argparse
import datetime
import json
import struct
import sys
import uuid
from pathlib import Path

sys.path.insert(0, str(Path(__file__).absolute().parent))
from pdbinfo import pdb_identity
from project import (BUILDER_SHA, CONFIG_SHA, ROOT, SOURCE_SHA, TOOL_SHA, TARGET_SHA,
                     TARGET_SIZE, Image, builder_files, check, checksum, digest, output,
                     project, read, save, sha, sources, toolchain, verify_vcbuild, write)


UTC = datetime.datetime(2013, 8, 5, 14, 4, 55, tzinfo=datetime.timezone.utc)
PDB = uuid.UUID('526ad9b6-54aa-4551-98cb-b1098c4bc7f0')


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
    original = json.loads(read(base/'inputs.json'))
    check(original['tools'] == toolchain() and original['builder'] == builder_files()
          and project(base/'source/proj') == cfg
          and original['sources'] == snapshot, 'Build inputs differ')
    vcbuild = verify_vcbuild(work, record['commands'], cfg, original['jobs'])
    check(record.get('vcbuild') == vcbuild and record['artifacts']['game.exe'] == vcbuild['sha256'],
          'VCBuild output changed')
    compiled = json.loads(read(base/'compile.json'))
    for item, entry in zip(compiled, cfg['translation_units'], strict=True):
        check(item['name'] == entry['object'] and item['source'] == entry['source']
              and sha(read(work/item['name'])) == item['sha256'], 'Object changed')
    check(all(sha(read(work/k)) == h for k, h in record['artifacts'].items()), 'Native outputs changed')
    return record


def replay(tag, *, check_edits=False):
    cfg = project()
    base = output(tag)
    dest = base/'Release'
    check(not dest.exists(), 'Historical output already exists')
    native = validate(base, cfg, check_edits=check_edits)
    work = base/'native'
    raw = read(work/'game.exe')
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
    check(len(final) == TARGET_SIZE and dst['sha256'] == TARGET_SHA,
          f"Release mismatch ({len(final)} bytes, SHA-256 {dst['sha256']}). "
          "The original native build has been preserved.")
    if check_edits:
        check(digest(sources(ROOT, cfg, exact=False)) == native['source'],
              'Sources changed during verification')
    path = dest/'th_kaikeidou.exe'
    write(path, final)
    save(base/'identity.json', dict(raw=src, historical=dst, native_receipt=sha(read(base/'native.json')),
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
                     help='Verify a native build against the current source tree and the original EXE digest')
    opts = cli.parse_args()
    replay(opts.name, check_edits=opts.check_edits)
