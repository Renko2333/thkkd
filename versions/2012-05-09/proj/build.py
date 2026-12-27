"""Build the Win32 project with Visual C++ 2008 Express SP1."""
import argparse
import ctypes as ct
import os
import platform
import subprocess
import sys
import time
import xml.etree.ElementTree as ET
from pathlib import Path

sys.path.insert(0, str(Path(__file__).absolute().parent))
from pdbinfo import source_status
from project import (BUILDER, BUILDER_SHA, CONFIG_SHA, ICON_SHA, PROJECT, PROJECT_INPUTS,
                     RC_SHA, ROOT, TOOLS, TOOL_SHA, VCBUILD_ATTEMPTS, Image, builder_files, check,
                     digest, output, project, read, retryable, safe, save, sha, sources, toolchain,
                     verify_vcbuild, vcbuild_args, write)


def environment(tmp, jobs):
    keep = ('SystemRoot', 'WINDIR', 'COMSPEC', 'SystemDrive',
            'PROCESSOR_ARCHITECTURE', 'NUMBER_OF_PROCESSORS')
    env = {k: os.environ[k] for k in keep if k in os.environ}
    win = Path(env['SystemRoot'])
    root = TOOLS/'native'
    paths = [root/'vc/bin', win/'System32', win, root/'sdk/bin', BUILDER/'vc/vcpackages']
    # This release uses the Platform SDK's math.h and CRT headers with the VC9 runtime.
    headers = [root/'sdk/include', root/'sdk/include/crt', root/'vc/include', root/'dxlib/include']
    libs = [root/d for d in ('vc', 'sdk', 'dxlib')]
    env.update(PATH=';'.join(map(str, paths)),
               INCLUDE=';'.join(map(str, headers)),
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
        report = read(work/log)
        rec['log_sha256'] = sha(report)
        # mt.exe can report a sharing error after replacing the executable.
        if rec['exit'] and b'c101008d' in report.lower() and (work/'game.exe').is_file():
            image = read(work/'game.exe')
            rec['manifest_error_image'] = dict(size=len(image), sha256=sha(image))
    save(work/(log+'.json'), rec)
    return rec


def build_project(base, cfg, env):
    # VCBuild can resume a failed tool launch or manifest step in the same
    # output directory. Retain the log from every attempt for verification.
    work = base/'native'
    commands = []
    for attempt in range(VCBUILD_ATTEMPTS):
        log = 'vcbuild.log' if not attempt else f'vcbuild.retry{attempt}.log'
        row = run_tool(work, env, log, vcbuild_args(cfg), cwd=base/'source/proj')
        commands.append(row)
        if row['exit'] == 0:
            return commands
        report = read(work/log).lower()
        if attempt+1 == VCBUILD_ATTEMPTS or row['error'] or not retryable(report):
            raise RuntimeError('VCBuild failed. See ' + str(work/log))
        print(f'VCBuild: retry {attempt+1}/{VCBUILD_ATTEMPTS-1} (see {log})', flush=True)
        time.sleep(min(2**attempt, 8))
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
    vcbuild = verify_vcbuild(work, commands, cfg, jobs)
    compiled = [dict(name=u['object'], source=u['source'], sha256=sha(read(work/u['object'])))
                for u in cfg['translation_units']]
    save(base/'compile.json', compiled)
    print(len(compiled), 'translation units built by VCBuild', flush=True)

    # Keep the binary exactly as VCBuild produced it, together with its PDB.
    native = read(work/'game.exe')
    manifest = check_manifest(work, native)
    check(sources(snapshot, cfg, exact=exact) == sources(ROOT, cfg, exact=exact) == ids, 'Sources changed')
    check(project(snapshot/'proj') == project() == cfg, 'Project changed')
    check(toolchain() == tools and builder_files() == builder, 'Toolchain changed')
    check(all(sha(read(work/r['name'])) == r['sha256'] for r in compiled), 'An object changed')
    artifacts = {n: sha(read(work/n)) for n in ('game.exe', 'game.map', 'game.pdb', 'vc90.pdb',
                 'game.exe.intermediate.manifest', 'application.res')}
    check(sha(native) == artifacts['game.exe'] == vcbuild['sha256'], 'VCBuild output changed')
    debug_sources = source_status(read(work/'game.pdb'), snapshot, ids)
    rec = dict(project=CONFIG_SHA, source=digest(ids), native_tools=TOOL_SHA, builder=BUILDER_SHA,
               commands=commands, vcbuild=vcbuild, inputs=sha(read(base/'inputs.json')),
               compile=sha(read(base/'compile.json')), embedded_manifest=manifest,
               artifacts=artifacts, size=len(native), pdb_sources=debug_sources, game_executed=False)
    save(base/'native.json', rec)
    print(f"Native PDB matches {debug_sources['matched']} of {len(ids)} source files")
    for name in debug_sources['mismatched']:
        print(f'Warning - VC9 recorded a different source checksum for {name}', file=sys.stderr)
    for name in debug_sources['missing']:
        print(f'No native PDB source record for {name}', file=sys.stderr)
    print('Native', len(native), 'bytes', vcbuild['sha256'])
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
