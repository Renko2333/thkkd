"""Read VC9 PDB identifiers and debug source checksums without modifying the file."""
import hashlib
import struct
import uuid
from pathlib import PureWindowsPath

from project import check, read


def pdb_streams(data):
    check(data[:32] == b'Microsoft C/C++ MSF 7.00\r\n\x1aDS\0\0\0', 'Not an MSF7 PDB')
    size, _, blocks, n, _, start = struct.unpack_from('<6I', data, 32)
    check(size in (512, 1024, 2048, 4096) and blocks*size == len(data) and start < blocks,
          'Invalid PDB block structure')

    def collect(seq, count):
        check(all(k < blocks for k in seq), 'Invalid MSF block index')
        return b''.join(data[i*size:i*size+size] for i in seq)[:count]

    pages = (n+size-1)//size
    check(pages*4 <= size, 'Unsupported MSF directory size')
    directory = collect(struct.unpack_from('<%dI' % pages, data, start*size), n)
    cnt = struct.unpack_from('<I', directory)[0]
    check(4 <= cnt <= n//4-1, 'Missing PDB streams')
    lengths = struct.unpack_from('<%dI' % cnt, directory, 4)
    cursor = 4+4*cnt
    streams = {}
    for i, length in enumerate(lengths):
        if length == 0xffffffff:
            continue
        count = (length+size-1)//size
        check(cursor + 4*count <= n, 'Invalid PDB stream length')
        streams[i] = collect(struct.unpack_from('<%dI' % count, directory, cursor), length)
        cursor += count*4
    check(cursor == n, 'Invalid stream indexes')
    check(1 in streams and 3 in streams, 'Missing PDB identity streams')
    return streams


def pdb_identity(data):
    streams = pdb_streams(data)
    age = struct.unpack_from('<I', streams[1], 8)[0]
    check(age == struct.unpack_from('<I', streams[3], 8)[0], 'DBI age differs')
    return str(uuid.UUID(bytes_le=streams[1][12:28])), age


def string_table(streams):
    """Find /names through the PDB info stream's named stream map."""
    info = streams[1]
    length, = struct.unpack_from('<I', info, 28)
    pos = 32 + length
    entries, capacity = struct.unpack_from('<II', info, pos)
    check(entries <= capacity, 'Invalid PDB stream map')
    pos += 8
    for _ in range(2):  # Present and deleted bit vectors
        words, = struct.unpack_from('<I', info, pos)
        pos += 4 + 4*words
    names = info[32:32+length]
    for _ in range(entries):
        offset, index = struct.unpack_from('<II', info, pos)
        pos += 8
        if names.startswith(b'/names\0', offset):
            data = streams[index]
            signature, version, size = struct.unpack_from('<III', data)
            check(signature == 0xeffeeffe and version == 1 and size <= len(data)-12,
                  'Invalid VC9 PDB string table')
            return data[12:12+size]
    raise ValueError('Missing PDB string table')


def file_records(streams):
    """Read CodeView file checksums for directly linked objects, excluding libraries."""
    names = string_table(streams)
    dbi = streams[3]
    size, = struct.unpack_from('<I', dbi, 24)
    pos, end = 64, 64+size
    while pos < end:
        index, symbols, c11, c13 = struct.unpack_from('<HIII', dbi, pos+34)
        first = dbi.index(0, pos+64, end)
        last = dbi.index(0, first+1, end)
        module, obj = dbi[pos+64:first], dbi[first+1:last]
        pos = (last+4) & ~3
        if not c13 or module != obj or not obj.lower().endswith(b'.obj'):
            continue
        data = streams[index]
        i = symbols + c11
        limit = i + c13
        check(limit <= len(data), 'Invalid PDB module size')
        while i < limit:
            kind, length = struct.unpack_from('<II', data, i)
            j, stop = i+8, i+8+length
            check(stop <= limit, 'Invalid PDB subsection size')
            i = (stop+3) & ~3
            if kind != 0xf4:  # DEBUG_S_FILECHKSMS
                continue
            while j < stop:
                offset, n, algorithm = struct.unpack_from('<IBB', data, j)
                check(j+6+n <= stop, 'Truncated PDB file checksum')
                path = names[offset:names.index(0, offset)].decode('utf8')
                yield path, algorithm, data[j+6:j+6+n]
                j = (j+6+n+3) & ~3


def source_status(data, snapshot, files):
    # The PDB supplies comparison data only. Open files from the build inventory.
    allowed = {PureWindowsPath(snapshot/name): name for name in files}
    seen = {}
    for path, algorithm, value in file_records(pdb_streams(data)):
        name = allowed.get(PureWindowsPath(path))
        if name is not None:
            seen.setdefault(name, set()).add((algorithm, value))
    mismatched = []
    for name, recorded in sorted(seen.items()):
        # VC9 emits type 1 (MD5) for its debugger. Build inputs use SHA-256.
        value = hashlib.md5(read(snapshot/name), usedforsecurity=False).digest()
        if recorded != {(1, value)}:
            mismatched.append(name)
    return dict(matched=len(seen)-len(mismatched), mismatched=mismatched,
                missing=sorted(set(files)-seen.keys()))
