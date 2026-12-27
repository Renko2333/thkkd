"""Prepare the original x86 tools locally from verified vendor releases."""
import argparse
import hashlib
import http.client
import os
import re
import struct
import subprocess
import sys
import tempfile
import time
import urllib.request
import zipfile
import zlib
from pathlib import Path

sys.path.insert(0, str(Path(__file__).absolute().parent))
from project import (BUILD, TOOLS, TOOL_SHA, Image, builder_files, check, project,
                     read, relative, safe, save, sha, toolchain, write)

VS = ('https://download.microsoft.com/download/e/8/e/e8eeb394-7f42-4963-a2d8-29559b738298/'
      'VS2008ExpressWithSP1ENUX1504728.iso', 784902144,
      '6d3b5eedfa461969c5d645871b53002d162a2e238486900d2fdf71774d53fb91')
SDK = ('https://download.microsoft.com/download/7/5/e/75ec7f04-4c8c-4f38-b582-966e76602643/'
       '5.2.3790.1830.15.PlatformSDK_Svr2003SP1_rtm.img', 414361600,
       '7ef138b07a8ed2e008371d8602900eb68e86ac2a832d16b53f462a9e64f24d53')
DX = ('https://dxlib.xsrv.jp/DxLib/DxLib_VC2_24c.exe', 4640592,
      '02e8b41bc6f6a6953349f863cf6b2c264f33cd716dde3b191fb0c8026cf028b0')
DGCA = ('https://web.archive.org/web/20130625042905id_/http://www.emit.jp/dgca/dgca_v110.zip',
        1474525, '92215ce6f1914f616bc08dfc5339d66348e3321b31e9945a7c04b612251a7872')


def verify(path, length, expected):
    check(path.is_file() and path.stat().st_size == length, f'Unexpected length for {path}')
    with path.open('rb') as f:
        actual = hashlib.file_digest(f, 'sha256').hexdigest()
    check(actual == expected, f'SHA-256 mismatch for {path} ({actual})')


def download(package):
    url, size, expected = package
    cache = safe(BUILD/'downloads')
    cache.mkdir(parents=True, exist_ok=True)
    name = url.rsplit('/', 1)[1]
    target = safe(cache/name)
    if target.exists():
        verify(target, size, expected)
        print('Verified cached', name, flush=True)
        return target

    # Keep an interrupted transfer for the next invocation. Discard a range
    # prefix if the server only supports full responses. Always hash the
    # complete file before opening it as an archive.
    part = safe(cache/(name+'.part'))
    for attempt in range(3):
        offset = part.stat().st_size if part.is_file() else 0
        if offset >= size:
            break
        headers = {'Range': f'bytes={offset}-'} if offset else {}
        request = urllib.request.Request(url, headers=headers)
        print('Downloading', name, f'({offset:,}/{size:,} bytes)', flush=True)
        try:
            with urllib.request.urlopen(request, timeout=150) as response:
                check(response.geturl().lower().startswith('https://'), 'Insecure download redirect')
                if response.status == 200:
                    offset = 0
                else:
                    check(response.status == 206 and offset and
                          response.getheader('Content-Range') == f'bytes {offset}-{size-1}/{size}',
                          'Unexpected HTTP range')
                with part.open('ab' if offset else 'wb') as output:
                    received = offset
                    while block := response.read(1024*1024):
                        received += len(block)
                        check(received <= size, 'Unexpected download size')
                        output.write(block)
                        if received // 2**26 != (received-len(block)) // 2**26:
                            print(f'  {received:,}/{size:,} bytes', flush=True)
                    if received == size:
                        break
        except (OSError, http.client.HTTPException) as exc:
            if attempt == 2:
                raise RuntimeError(f'Download failed for {url}. Check the network or place '
                                   f'the verified package in {cache}') from exc
            print('Retrying after', exc, flush=True)
        time.sleep(2**attempt)
    try:
        verify(part, size, expected)
    except ValueError:
        if part.exists() and part.stat().st_size >= size:
            raise ValueError(f'Invalid download. Remove {part} and try again.') from None
        raise
    part.rename(target)
    print('Verified', name, expected, flush=True)
    return target


def extract_dxlib(archive, utility, work, dest):
    """Use the console DGCA reader on the verified archive, without running the SFX."""
    work.mkdir()
    with zipfile.ZipFile(utility) as zip_file:
        command = zip_file.read('DGCA/dgcac.exe')
    check(sha(command) == '9b8b4a8515bb29c75bdc380a1c1aef161fd13f316977d3ab50cfddaa41ad9e97',
          'Unexpected DGCA reader')
    exe = work/'dgcac.exe'
    write(exe, command)

    data = read(archive)
    pos = max(offset + size for _, size, offset in Image(data).sections.values())
    signature, length, extra = struct.unpack_from('<4sIQ', data, pos)
    check(signature == b'DGCS' and length == 32, 'Invalid DGCA wrapper')
    pos += length + extra
    signature, length, extra = struct.unpack_from('<4sIQ', data, pos)
    check(signature == b'DGCA' and length == 32 and pos + length + extra == len(data),
          'Invalid DGCA archive')
    write(work/'dxlib.dgc', data[pos:])

    env = {key: os.environ[key] for key in ('SystemRoot', 'WINDIR', 'SystemDrive')}
    env.update(PATH=str(Path(env['SystemRoot'])/'System32'), TMP=str(work), TEMP=str(work))

    def dgca(*args):
        result = subprocess.run([exe, *args], cwd=work, env=env, capture_output=True,
                                stdin=subprocess.DEVNULL, creationflags=subprocess.CREATE_NO_WINDOW,
                                timeout=120)
        check(result.returncode == 0, 'Could not read the DX Library 2.24c archive')
        return result.stdout

    # The old extractor expands the entire tree. Check its listing first,
    # then retain only the development headers and libraries from the SDK.
    names = set()
    members = {}
    total = 0
    rows = dgca('l', '-u', '-w340', 'dxlib.dgc').decode('utf8').splitlines()[3:-1]
    for row in rows:
        m = re.fullmatch(r'(.+?)\s+\d{4}/\d+/\d+\s+\d+:\d+:\d+\s+'
                         r'(\d+)\s+\d+\s+.*?\s+([\da-fA-F]{8})\s*', row)
        check(m is not None, 'Invalid DGCA listing')
        name = relative(m[1].replace('\\', '/'))
        check(name.parts[0] == 'DxLib_VC' and not os.path.isreserved(str(name))
              and str(name).casefold() not in names, 'Unexpected archive path')
        names.add(str(name).casefold())
        total += int(m[2])
        if (len(name.parts) == 3 and name.parts[1] == 'プロジェクトに追加すべきファイル_VC用'
                and name.suffix.lower() in ('.h', '.lib')):
            members[name] = (int(m[2]), int(m[3], 16))
    check(len(names) == 211 and len(members) == 18 and total < 100*1024*1024,
          'Unexpected DX Library contents')
    print('Extracting DX Library 2.24c', flush=True)
    folder = work/'unpacked'
    folder.mkdir()
    dgca('e', '-u', 'dxlib.dgc', folder.name)
    for name, (size, crc) in members.items():
        content = read(safe(folder/name))
        check(len(content) == size and zlib.crc32(content) == crc, 'Damaged ' + name.name)
        directory = 'include' if name.suffix.lower() == '.h' else 'lib'
        write(dest/directory/name.name, content)


def prepare():
    check(os.name == 'nt' and sys.maxsize > 2**32, 'Use 64-bit Python on Windows')
    project()
    if safe(TOOLS).exists():
        toolchain()
        builder_files()
        print('Verified existing toolchain', TOOL_SHA, flush=True)
        return

    import vc9
    packages = [VS, SDK, DX, DGCA]
    iso, platform_sdk, dxlib, reader = map(download, packages)
    with tempfile.TemporaryDirectory(dir=safe(BUILD), prefix='prepare-') as folder:
        work = safe(Path(folder))
        candidate = work/'inputs'
        native = candidate/'native'
        vc9.install(iso, work, native, candidate/'builder')
        vc9.install_sdk(platform_sdk, work/'psdk', native/'sdk')
        extract_dxlib(dxlib, reader, work/'dx', native/'dxlib')
        builder = builder_files(candidate/'builder')
        ids = toolchain(candidate)
        save(candidate/'inputs.json', dict(packages=packages, files=ids, builder=builder,
                                           inventory=TOOL_SHA))
        candidate.rename(TOOLS)
    print('Installed and verified', len(ids), 'toolchain files and', len(builder), 'VCBuild files',
          flush=True)


if __name__ == '__main__':
    argparse.ArgumentParser(description=__doc__).parse_args()
    prepare()
