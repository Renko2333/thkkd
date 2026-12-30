"""Windows project layout, input checks and read-only PE32 helpers."""
import ctypes as ct
import hashlib
import json
import os
import re
import struct
import time
import xml.etree.ElementTree as ET
from ctypes import wintypes as wt
from pathlib import Path, PurePosixPath

PROJECT = Path(__file__).absolute().parent
ROOT = PROJECT.parent
DEFAULT_ORIGINAL = ROOT / 'original' / 'th_kaikeidou.exe'
BUILD = ROOT / 'build'
TOOLS = BUILD / 'vc9-inputs'
BUILDER = TOOLS / 'builder'
SOLUTION_FILE = 'th_kaikeidou.sln'
PROJECT_FILE = 'th_kaikeidou.vcproj'
BUILD_SHEET = 'build.vsprops'
PROJECT_INPUTS = (SOLUTION_FILE, PROJECT_FILE, BUILD_SHEET, 'application.rc', 'application.ico')
TOOL_COMMANDS = (b'cl.exe @', b'rc.exe ', b'link.exe @', b'mt.exe @')
# Allow a failed launch of each tool in addition to the normal retries.
VCBUILD_ATTEMPTS = 5 + len(TOOL_COMMANDS)
TARGET_SIZE = 2400256
TARGET_SHA = 'b0930fa7700bbd36e4c1ca6b158766f5dc994e5fb0caaa979cd3864016ef4642'
PUBLIC_SHA = 'fbea0dcf8f99025e551b108d290739a30747a1e08f9132f1a5b4184f90daddbe'
CONFIG_SHA = '8c67b2f5106be80f9c843a2595c1daaaadf98a4f4c2e2df0820a40fb44712a8b'
SOURCE_SHA = '7b66ae824ac21bf024fcd65546901e25ce6eacc996f48dee5a3c07fac02715c9'
TOOL_SHA = '4795cee4ceee1353a3578cc4796ec8828628c7a06b2d17929dc235e14d7c016b'
BUILDER_SHA = 'b13c2a4bbb06ba060cf9a0e6694afde6a3831fda848e03ced93f53b0762317f7'
RC_SHA = '32539d149717b92675080014042ee0444f534cadd6262747035ea1324a80d217'
ICON_SHA = 'ed2ca284a747ebc225e9d0d282b6126519c96547eacaa6d5818b0d46cd0a2658'
ORIGINAL_ICON_SHA = 'bc81d88ceb2a2daa1452236dcf3ceb50d4570b3c8902fb86b5fefddebd8da57e'


def check(condition, message):
    if not condition:
        raise ValueError(message)


def sha(data):
    return hashlib.sha256(data).hexdigest()


def digest(index):
    return sha(json.dumps(index, sort_keys=True, separators=(',', ':')).encode('ascii'))


def read(path):
    # Windows shell indexing may briefly hold an exclusive file handle.
    for retry in range(16):
        try:
            return path.read_bytes()
        except PermissionError as exc:
            if retry == 15 or getattr(exc, 'winerror', None) not in (32, 33):
                raise
            time.sleep(0.2)


def safe(path):
    for component in (*reversed(path.parents), path):
        if component.exists() or component.is_symlink():
            check(not component.is_symlink() and
                  not getattr(component.lstat(), 'st_file_attributes', 0) & 0x400,
                  'Unsafe path ' + str(component))
    return path


def relative(name):
    q = PurePosixPath(name)
    check(not q.is_absolute() and '\\' not in name and ':' not in name and
          all(x not in ('', '.', '..') and x.rstrip(' .') == x for x in name.split('/')),
          'Invalid relative path ' + name)
    return q


def output(tag):
    check(re.fullmatch(r'[a-zA-Z0-9][a-zA-Z0-9_-]{0,28}', tag)
          and not re.fullmatch(r'CON|PRN|AUX|NUL|COM\d|LPT\d|vc9-inputs|downloads', tag, re.I),
          'Expected a new output name')
    return safe(BUILD / tag)


def write(path, data):
    path.parent.mkdir(parents=True, exist_ok=True)
    with path.open('xb') as f:
        f.write(data)
    check(read(path) == data, 'Write verification failed for ' + str(path))


def save(path, record):
    write(path, (json.dumps(record, ensure_ascii=False, indent=2) + '\n').encode('utf-8'))


def read_original(path):
    check(path.is_file(), f'Original EXE not found: {path}')
    check(path.stat().st_size == TARGET_SIZE, f'Wrong original EXE size: {path}')
    data = read(path)
    check(len(data) == TARGET_SIZE and sha(data) == TARGET_SHA,
          f'Wrong original EXE for this version: {path} (expected SHA-256 {TARGET_SHA})')
    return data


def image_icon(image):
    # A single 32x32, 8-bit MAINICON. The ICO directory uses a file offset
    # in place of the group's 16-bit RT_ICON resource ID.
    group = image.resource(14, 'MAINICON', 1033)
    check(group == struct.pack('<HHHBBBBHHIH', 0, 1, 1, 32, 32, 0, 0, 1, 8, 2216, 1),
          'Unexpected MAINICON group')
    return group[:-2] + struct.pack('<I', 22) + image.resource(3, 1, 1033)


def project(folder=PROJECT, *, icon_sha=ICON_SHA):
    files = {name: read(safe(folder/name)) for name in PROJECT_INPUTS}
    check(digest({k: sha(files[k]) for k in (SOLUTION_FILE, PROJECT_FILE, BUILD_SHEET)}) == CONFIG_SHA,
          'Project options changed')
    check(sha(files['application.rc']) == RC_SHA, 'Resource source changed')
    check(sha(files['application.ico']) == icon_sha, 'Application icon mismatch')

    # VCBuild takes its link inputs in project order. Keep one file list.
    doc = ET.fromstring(files[PROJECT_FILE].decode('cp932'))
    [config] = doc.findall("Configurations/Configuration[@Name='Release|Win32']")
    units = []
    for entry in doc.iter('File'):
        path = entry.attrib['RelativePath'].replace('\\', '/')
        if path.endswith('.cpp'):
            check(path.startswith('../src/'), 'Source outside src')
            src = relative(path[3:])
            units.append(dict(source=src.as_posix(), object=src.stem+'.obj'))
    check(len(units) == len({u['object'].casefold() for u in units}) == 54, 'Invalid object list')
    sheet = ET.fromstring(files[BUILD_SHEET])
    linker = sheet.find("Tool[@Name='VCLinkerTool']")
    alt = linker.attrib['AdditionalOptions'].removeprefix('/PDBALTPATH:')
    check(alt.startswith('"') and alt.endswith('"'), 'Expected a quoted PDB path')
    return dict(configuration=config.attrib['Name'], translation_units=units, pdb_path=alt[1:-1])


def inventory(root):
    safe(root)
    entries = {}
    for folder, subdirs, files in os.walk(root, followlinks=False):
        parent = Path(folder)
        for name in subdirs + files:
            p = parent / name
            check(not getattr(p.lstat(), 'st_file_attributes', 0) & 0x400 and
                  not p.is_symlink(), 'Reparse point in input tree')
        for name in files:
            p = parent / name
            entries[p.relative_to(root).as_posix()] = sha(read(p))
    return dict(sorted(entries.items()))


def sources(root, cfg, *, exact=True):
    records = {}
    for folder in ('src', 'include'):
        for name, file_hash in inventory(root / folder).items():
            records[folder + '/' + name] = file_hash
    if exact:
        check(digest(records) == SOURCE_SHA,
              'Source snapshot differs from the verified CP932 tree. '
              'Check line endings or use --native-only for a modified tree.')
    check({s for s in records if s.endswith('.cpp')} ==
          {t['source'] for t in cfg['translation_units']}, 'Unit inventory changed')
    return records


def toolchain(root=TOOLS):
    records = inventory(root / 'native')
    check(len(records) == 1463 and digest(records) == TOOL_SHA, 'Unverified VC9 installation')
    return records


def builder_files(root=BUILDER):
    records = inventory(root)
    check(digest(records) == BUILDER_SHA, 'Unverified VCBuild installation')
    return records


def vcbuild_args(cfg):
    return [str(BUILDER/'vc/vcpackages/vcbuild.exe'), '/useenv', '/logcommands', '/nocolor',
            '/override:'+BUILD_SHEET, SOLUTION_FILE, cfg['configuration']]


def command_log(work, row):
    log = read(work/row['log'])
    check(row['error'] is None and sha(log) == row['log_sha256'] and
          json.loads(read(work/(row['log']+'.json'))) == row, 'Command receipt changed')
    return log


def failed_launch(report):
    match = re.search(rb"(?m)^project : error prj0003 : error spawning '[^\r\n]*"
                      rb"\\vc9-inputs\\native\\(?:vc|sdk)\\bin\\(cl|rc|link|mt)\.exe'\.\r?$", report)
    return match[1] + b'.exe' if match else None


def retryable(report):
    return (b'c101008d' in report or (b'd8027' in report and b'c2.dll' in report)
            or failed_launch(report) is not None)


def verify_vcbuild(work, commands, cfg, jobs):
    # /logcommands records the native compiler and linker response files
    # even though VCBuild removes the temporary .rsp files afterwards.
    check(1 <= len(commands) <= VCBUILD_ATTEMPTS and commands[-1]['exit'] == 0,
          'VCBuild did not succeed')
    reports = []
    units = cfg['translation_units']
    expected = [u['object'].lower().encode('ascii') for u in units]
    launched = set()
    links = 0
    for i, row in enumerate(commands):
        check(row['args'] == vcbuild_args(cfg), 'Unexpected project command')
        report = command_log(work, row).lower()
        failed = failed_launch(report)
        if i != len(commands)-1:
            check(row['exit'] != 0 and retryable(report), 'Unexpected retry')
        else:
            check(failed is None, 'A build tool did not start')
        # VCBuild logs the response file before starting the tool. Check every
        # attempted link, but count only commands that actually started.
        for marker in TOOL_COMMANDS:
            if marker in report and marker.split()[0] != failed:
                launched.add(marker)
        objects = re.findall(rb'"\.\.\\\.\.\\native\\([^"\\]+\.obj)"', report)
        if objects or b'link.exe @' in report:
            check(objects == expected and report.count(b'link.exe @') == 1, 'Link inputs differ')
            if failed != b'link.exe':
                links += 1
        reports.append(report)
    check(len(launched) == len(TOOL_COMMANDS) and links == 1,
          'Incomplete VCBuild log or repeated link')
    log = b'\n'.join(reports)
    files = re.findall(rb'"\.\.\\(src\\[^"]+\.cpp)"', log)
    check({f.decode('ascii').replace('\\', '/') for f in files} ==
          {u['source'].lower() for u in units}, 'Compile inputs differ')
    check(f'/mp{jobs}'.encode('ascii') in log, 'Unexpected compiler parallelism')
    data = read(work/'game.exe')
    native = verify_native_image(data, reports)
    if native['checksum'] == 0:
        # A successful retry that skips an identical manifest leaves the
        # entire executable in the state observed on the failed attempt.
        check(commands[-2].get('manifest_error_image') ==
              dict(size=len(data), sha256=native['sha256']),
              'Cannot confirm unchanged EXE after manifest retry')
    return native


def verify_native_image(data, reports):
    # A resumed manifest step can find the resource already embedded and
    # leave LINK's zero checksum intact. Require a successful mt.exe retry
    # with no intervening link before accepting this particular output.
    resumed = (len(reports) > 1 and b'c101008d' in reports[-2] and b'mt.exe @' in reports[-2]
               and b'mt.exe @' in reports[-1] and b'link.exe @' not in reports[-1])
    image = Image(data)
    stored = image.u32(image.opt+64)
    computed = checksum(data)
    check(stored == computed or (resumed and stored == 0), 'Incorrect native checksum')
    return dict(sha256=sha(data), checksum=stored, computed_checksum=computed,
                resumed_manifest=resumed)


def checksum(data):
    # Two independent computations. The PE value is an output, not a project input.
    api = ct.WinDLL('imagehlp.dll', use_last_error=True, winmode=0x800)
    fn = api.CheckSumMappedFile
    fn.argtypes = [ct.c_void_p, wt.DWORD, ct.POINTER(wt.DWORD), ct.POINTER(wt.DWORD)]
    fn.restype = ct.c_void_p
    mem = ct.create_string_buffer(data)
    old = wt.DWORD()
    result = wt.DWORD()
    addr = fn(mem, len(data), ct.byref(old), ct.byref(result))
    if not addr:
        raise ct.WinError(ct.get_last_error())
    image = Image(data)
    pos = image.opt+64
    check(addr-ct.addressof(mem) == image.nt and old.value == image.u32(pos)
          and mem.raw[:len(data)] == data, 'Invalid CheckSumMappedFile call')
    values = data[:pos] + bytes(4) + data[pos+4:] + bytes(len(data) % 2)
    total = sum(memoryview(values).cast('H'))
    while total >> 16:
        total = (total & 65535) + (total >> 16)
    check(total+len(data) == result.value, 'PE checksum implementations disagree')
    return result.value


class Image:
    """Read a PE32 file as data. Resolve all payloads via section raw extents."""

    def __init__(self, data):
        self.data = data
        self.nt = self.u32(60)
        check(data[:2] == b'MZ' and data[self.nt:self.nt+4] == b'PE\0\0', 'Bad PE signature')
        self.coff = self.nt + 4
        self.opt = self.coff + 20
        check(self.u16(self.coff) == 0x14c and self.u16(self.opt) == 0x10b, 'Expected x86 PE32')
        first = self.opt + self.u16(self.coff + 16)
        self.sections = {}
        for index in range(self.u16(self.coff + 2)):
            name, virtual, rva, size, offset = struct.unpack_from('<8s4I', data, first+index*40)
            name = name.rstrip(b'\0').decode('ascii')
            check(name not in self.sections and offset+size <= len(data), 'Invalid PE section')
            self.sections[name] = (rva, size, offset)

    def u16(self, pos):
        return struct.unpack_from('<H', self.data, pos)[0]

    def u32(self, pos):
        return struct.unpack_from('<I', self.data, pos)[0]

    def raw(self, rva, size):
        match = [p+rva-base for base, n, p in self.sections.values()
                 if base <= rva and rva+size <= base+n]
        check(len(match) == 1, 'Invalid RVA range')
        return match[0]

    def section(self, name):
        _, size, offset = self.sections[name]
        return self.data[offset:offset+size]

    def directory(self, index):
        check(index < self.u32(self.opt+92), 'Missing PE data directory')
        return struct.unpack_from('<II', self.data, self.opt+96+index*8)

    def resource(self, kind, name, lang):
        rva, extent = self.directory(2)
        base = self.raw(rva, extent)
        start = base
        for level, wanted in enumerate((kind, name, lang)):
            check(base <= start <= base+extent-16, 'Invalid resource directory')
            count = self.u16(start+12) + self.u16(start+14)
            check(start+16+count*8 <= base+extent, 'Invalid resource count')
            hits = []
            for i in range(count):
                key, dest = struct.unpack_from('<II', self.data, start+16+8*i)
                if key >> 31:
                    pos = base+(key & 0x7fffffff)
                    check(pos+2 <= base+extent, 'Invalid resource name')
                    end = pos + 2 + 2*self.u16(pos)
                    check(end <= base+extent, 'Invalid resource name length')
                    key = self.data[pos+2:end].decode('utf-16le')
                if key == wanted:
                    check((dest >> 31) == int(level < 2), 'Invalid resource depth')
                    hits.append(base+(dest & 0x7fffffff))
            check(len(hits) == 1, 'Expected exactly one resource')
            start = hits[0]
        check(start+16 <= base+extent, 'Invalid resource leaf')
        addr, length = struct.unpack_from('<II', self.data, start)
        check(rva <= addr and addr+length <= rva+extent, 'Invalid resource size')
        pos = self.raw(addr, length)
        return self.data[pos:pos+length]
