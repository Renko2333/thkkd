"""Build the Win32 project with Visual C++ 2008 Express SP1."""
import argparse
import ctypes as ct
import os
import platform
import subprocess
import sys
import time
import xml.etree.ElementTree as ET
from ctypes import wintypes as wt
from pathlib import Path

sys.path.insert(0, str(Path(__file__).absolute().parent))
from project import (BUILDER, BUILDER_SHA, CONFIG_SHA, ICON_SHA, PROJECT, PROJECT_INPUTS,
                     RC_SHA, ROOT, TOOLS, TOOL_SHA, Image, builder_files, check, checksum,
                     digest, output, project, read, safe, save, sha, sources, toolchain,
                     verify_build_log, vcbuild_args, write)


def environment(tmp, jobs):
    keep = ('SystemRoot', 'WINDIR', 'COMSPEC', 'SystemDrive',
            'PROCESSOR_ARCHITECTURE', 'NUMBER_OF_PROCESSORS')
    env = {k: os.environ[k] for k in keep if k in os.environ}
    win = Path(env['SystemRoot'])
    root = TOOLS/'native'
    paths = [root/'vc/bin', win/'System32', win, root/'sdk/bin', BUILDER/'vc/vcpackages']
    libs = [root/d for d in ('vc', 'sdk', 'dxlib')]
    env.update(PATH=';'.join(map(str, paths)),
               INCLUDE=';'.join(str(d/'include') for d in libs),
               LIB=';'.join(str(d/'lib') for d in libs),
               VSINSTALLDIR=str(BUILDER)+'\\', VCINSTALLDIR=str(BUILDER/'vc')+'\\',
               WindowsSdkDir=str(root/'sdk')+'\\', BuildJobs=str(jobs), TMP=str(tmp), TEMP=str(tmp))
    return env


def run_tool(work, env, log, argv, *, cwd=None):
    cwd = cwd or work
    args = [str(x) for x in argv]
    rec = dict(args=args, command=subprocess.list2cmdline(args), cwd=str(cwd),
               log=log, exit=None, error=None)
    started = time.monotonic()
    try:
        with (work/log).open('xb') as stream:
            rec['exit'] = subprocess.run(args, cwd=cwd, stdin=subprocess.DEVNULL,
                env=env, stdout=stream, stderr=subprocess.STDOUT,
                creationflags=subprocess.CREATE_NO_WINDOW, timeout=300).returncode
    except (OSError, subprocess.TimeoutExpired) as exc:
        rec['error'] = str(exc)
    rec['seconds'] = round(time.monotonic()-started, 4)
    if (work/log).exists():
        rec['log_sha256'] = sha(read(work/log))
    save(work/(log+'.json'), rec)
    return rec


def ready(path):
    system = ct.WinDLL('kernel32', use_last_error=True)
    create = system.CreateFileW
    create.argtypes = [wt.LPCWSTR, wt.DWORD, wt.DWORD, ct.c_void_p,
                       wt.DWORD, wt.DWORD, wt.HANDLE]
    create.restype = wt.HANDLE
    system.CloseHandle.argtypes = [wt.HANDLE]
    start = time.monotonic()
    successes = 0
    while time.monotonic()-start < 20:
        handle = create(str(path), 0xc0000000, 0, None, 3, 0, None)
        if handle == ct.c_void_p(-1).value:
            err = ct.get_last_error()
            if err not in (32, 33):
                raise ct.WinError(err)
            successes = 0
        else:
            check(system.CloseHandle(handle), 'Failed to close temporary file handle')
            successes += 1
            if successes == 4:
                return round(time.monotonic()-start, 4)
        time.sleep(0.25)
    raise TimeoutError('The output is still in use')


def build_project(base, cfg, env):
    # The new output directory starts empty. If Windows holds the executable
    # during manifest embedding, VCBuild can resume that step on its own.
    work = base/'native'
    commands = []
    for attempt in range(5):
        log = 'vcbuild.log' if not attempt else f'vcbuild.retry{attempt}.log'
        row = run_tool(work, env, log, vcbuild_args(cfg), cwd=base/'source/proj')
        commands.append(row)
        if row['exit'] == 0:
            return commands
        report = read(work/log).lower()
        if (attempt == 4 or row['error'] or
                not (b'c101008d' in report or (b'd8027' in report and b'c2.dll' in report))):
            raise RuntimeError('VCBuild failed. See ' + str(work/log))
        print(f'VCBuild: retry {attempt+1}/4 (see {log})', flush=True)
        time.sleep(2**attempt)
    raise RuntimeError('VCBuild did not finish')


def check_manifest(work, data):
    image = Image(data)
    check(image.resource(3, 1, 1033) == read(PROJECT/'application.ico')[22:], 'Icon mismatch')
    xml = image.resource(24, 1, 1033)
    attrs = [v.attrib for v in ET.fromstring(xml).iter() if v.tag.endswith('requestedExecutionLevel')]
    check(attrs == [{'level': 'asInvoker', 'uiAccess': 'false'}], 'Unexpected execution level')
    source = read(work/'game.exe.intermediate.manifest')
    check(ET.canonicalize(xml) == ET.canonicalize(source), 'Embedded manifest differs')
    return sha(xml)


def build(tag, jobs, *, exact=True):
    check(os.name == 'nt', 'Use Windows')
    cfg = project()
    base = output(tag)
    check(not base.exists(), 'Choose a new output folder')
    ids = sources(ROOT, cfg, exact=exact)
    if not safe(BUILDER).exists():
        from prepare import prepare
        prepare()
    tools = toolchain()
    builder = builder_files()
    base.mkdir(parents=True)
    work = base/'native'
    work.mkdir()
    tmp = base/'temp'
    tmp.mkdir()
    env = environment(tmp, jobs)
    snapshot = base/'source'
    for name in ids:
        write(snapshot/name, read(ROOT/name))
    for name in PROJECT_INPUTS:
        write(snapshot/'proj'/name, read(PROJECT/name))
    check(project(snapshot/'proj') == cfg and sources(snapshot, cfg, exact=exact) == ids,
          'Snapshot changed')
    save(base/'inputs.json', dict(sources=ids, tools=tools, builder=builder, icon=ICON_SHA,
         resource=RC_SHA, project=CONFIG_SHA, compiler_environment=env, platform=platform.platform(),
         acp=ct.windll.kernel32.GetACP(), oemcp=ct.windll.kernel32.GetOEMCP(),
         jobs=jobs, game_executed=False))

    commands = build_project(base, cfg, env)
    verify_build_log(work, commands, cfg, jobs)
    compiled = [dict(name=u['object'], source=u['source'], sha256=sha(read(work/u['object'])))
                for u in cfg['translation_units']]
    save(base/'compile.json', compiled)
    print(len(compiled), 'translation units built by VCBuild', flush=True)

    # After a sharing violation mt.exe may find the resource already embedded
    # and leave a zero checksum. Only the VC9 editor may complete that field.
    exe = work/'game.exe'
    mid = read(exe)
    write(base/'before-checksum.exe', mid)
    manifest = check_manifest(work, mid)
    image = Image(mid)
    at = image.opt+64
    editor = None
    if image.u32(at) == 0:
        ready(exe)
        editor = run_tool(work, env, 'release.log',
                          [TOOLS/'native/vc/bin/link.exe', '/edit', '/release', 'game.exe'])
        check(editor['exit'] == 0, 'Checksum editor failed. See ' + str(work/'release.log'))
    final = read(exe)
    check(mid[:at] == final[:at] and mid[at+4:] == final[at+4:], 'Unexpected checksum edits')
    check(Image(final).u32(at) == checksum(final), 'Incorrect native checksum')
    check(sources(snapshot, cfg, exact=exact) == sources(ROOT, cfg, exact=exact) == ids, 'Sources changed')
    check(project(snapshot/'proj') == project() == cfg, 'Project changed')
    check(toolchain() == tools and builder_files() == builder, 'Toolchain changed')
    check(all(sha(read(work/r['name'])) == r['sha256'] for r in compiled), 'An object changed')
    artifacts = {n: sha(read(work/n)) for n in ('game.exe', 'game.map', 'game.pdb', 'vc90.pdb',
                 'game.exe.intermediate.manifest', 'application.res')}
    rec = dict(project=CONFIG_SHA, source=digest(ids), native_tools=TOOL_SHA, builder=BUILDER_SHA,
               commands=commands, editor=editor, inputs=sha(read(base/'inputs.json')),
               compile=sha(read(base/'compile.json')), embedded_manifest=manifest,
               pre_checksum=sha(mid), artifacts=artifacts, size=len(final), game_executed=False)
    save(base/'native.json', rec)
    print('Native', len(final), 'bytes', sha(final))
    return base


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('name', help='New directory name beneath build')
    cli.add_argument('--jobs', type=int, choices=range(1, 9), default=4)
    cli.add_argument('--native-only', action='store_true',
                     help='Allow source edits and stop after creating the local EXE and PDB')
    opts = cli.parse_args()
    build(opts.name, opts.jobs, exact=not opts.native_only)
    if not opts.native_only:
        from identity import replay
        replay(opts.name)
