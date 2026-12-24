#!/usr/bin/env python3
"""Set up a contributor machine, check everything, and prove it with a self-test. Re-run any time.

  python tools/setup.py                         interactive: asks for what it cannot find
  python tools/setup.py --image PATH --name YOU --yes
  python tools/setup.py --fetch-compiler --accept-msvc-license ...   (Linux/macOS: download the compiler with msvc-wine)

What it does:
  1. checks Python and git, installs capstone if missing;
  2. checks your image: the D2R build 91923 image (d2r91923.exe), SHA-256 in build/config.json (not distributed here);
  3. finds the MSVC v14.28 (VS2019 16.9) x64 compiler: --cl, an existing Visual Studio install (Windows), or a
     copy of the toolset folder at ~/msvc1428 (any OS; run under wine off Windows); on Linux/macOS it can download it (--fetch-compiler, needs wine64 and msitools);
     every code-generating file is checked against build/toolchain.sha256;
  4. clones D2MOO (MIT, the naming reference) to ~/refs/D2MOO and Iblis-Codex to ~/refs/Iblis-Codex;
  5. writes ~/.iblis-2r.json;
  6. self-test: recompiles a verified function from queue/matched/ and requires EQUAL.
"""
import argparse, glob, hashlib, json, os, platform, re, shutil, subprocess, sys, tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CFG = json.load(open(os.path.join(ROOT, 'build', 'config.json')))
sys.stdout.reconfigure(line_buffering=True)   # keep progress and errors in order when piped
SETTINGS = os.path.expanduser('~/.iblis-2r.json')
CACHE = os.path.expanduser(os.environ.get('IBLIS_CACHE', '~/.cache/iblis-2r'))
WINDOWS = os.name == 'nt'

ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
ap.add_argument('--image', help='path to the decoded image (d2r91923.exe)')
ap.add_argument('--cl', help='path to cl.exe of the v14.28 x64 toolset')
ap.add_argument('--name', help='your contributor name (recorded on claims and submissions)')
ap.add_argument('--fetch-compiler', action='store_true', help='download the compiler with msvc-wine if not found')
ap.add_argument('--accept-msvc-license', action='store_true',
                help="you have read and accept Microsoft's Visual Studio Build Tools licence (needed by --fetch-compiler)")
ap.add_argument('--wine', help='wine64 binary (default: found automatically)')
ap.add_argument('--wineprefix', default=os.path.expanduser('~/.wine-iblis'))
ap.add_argument('--no-d2moo', action='store_true', help='do not clone D2MOO or Iblis-Codex')
ap.add_argument('--allow-unpinned', action='store_true', help='accept a compiler whose files do not match the pins')
ap.add_argument('--yes', action='store_true', help='never ask; fail instead of prompting')
a = ap.parse_args()
old = json.load(open(SETTINGS)) if os.path.exists(SETTINGS) else {}


def step(msg):
    print('\n== ' + msg)


def ok(msg):
    print('   ok: ' + msg)


def fail(msg):
    print('\nerror: ' + msg, file=sys.stderr)
    sys.exit(2)


def ask(question, default=None):
    if a.yes or not sys.stdin.isatty():
        if default is None:
            fail('%s (pass it on the command line)' % question)
        return default
    ans = input('   %s%s: ' % (question, ' [%s]' % default if default else '')).strip()
    return ans or default


def sha256(path):
    h = hashlib.sha256()
    with open(path, 'rb') as f:
        for chunk in iter(lambda: f.read(1 << 20), b''):
            h.update(chunk)
    return h.hexdigest()


# 1 ---------------------------------------------------------------------------------------------------------------
step('Python, git, capstone')
if sys.version_info < (3, 9):
    fail('Python 3.9 or later is needed (this is %s)' % platform.python_version())
if not shutil.which('git'):
    fail('git is not on PATH')
try:
    import capstone  # noqa: F401
except ImportError:
    print('   installing capstone (for the briefs)...')
    r = subprocess.run([sys.executable, '-m', 'pip', 'install', '-q', 'capstone'], capture_output=True, text=True)
    if r.returncode:
        r = subprocess.run([sys.executable, '-m', 'pip', 'install', '-q', '--user', '--break-system-packages', 'capstone'],
                           capture_output=True, text=True)
    if r.returncode:
        fail('could not install capstone: run  %s -m pip install capstone' % sys.executable)
ok('Python %s, %s, capstone' % (platform.python_version(), subprocess.run(['git', '--version'], capture_output=True, text=True).stdout.strip()))

# 2 ---------------------------------------------------------------------------------------------------------------
step('the image')
want = CFG['image']['sha256']
image = a.image or old.get('image')
if not image:
    for c in ('~/d2r91923.exe', os.path.join(ROOT, '..', 'd2r91923.exe')):
        if os.path.exists(os.path.expanduser(c)):
            image = os.path.expanduser(c)
            break
if not image:
    image = ask('path to the image (d2r91923.exe; ask the project owner if you do not have it)')
image = os.path.abspath(os.path.expanduser(image))
if not os.path.exists(image):
    fail('no file at %s' % image)
if sha256(image) != want:
    fail('%s does not hash to %s: it is not the image of build 91923 (contrib/CLOUD_LANE.md says where to get it)' % (image, want[:16] + '...'))
if os.path.commonpath([image, ROOT]) == ROOT:
    fail('keep the image outside the repository (it must never be committed): %s' % image)
ok(image)

# 3 ---------------------------------------------------------------------------------------------------------------
step('the compiler (MSVC v14.28, VS2019 16.9, x64)')
pins = {}
for line in open(os.path.join(ROOT, 'build', 'toolchain.sha256')):
    if line.strip() and not line.startswith('#'):
        h, f = line.split()
        pins[f] = h


def candidates():
    pats = []
    if WINDOWS:
        vswhere = os.path.join(os.environ.get('ProgramFiles(x86)', r'C:\Program Files (x86)'),
                               'Microsoft Visual Studio', 'Installer', 'vswhere.exe')
        roots = []
        if os.path.exists(vswhere):
            r = subprocess.run([vswhere, '-all', '-products', '*', '-property', 'installationPath'], capture_output=True, text=True)
            roots = r.stdout.split()
        for pf in (os.environ.get('ProgramFiles(x86)'), os.environ.get('ProgramFiles')):
            if pf:
                roots += glob.glob(os.path.join(pf, 'Microsoft Visual Studio', '*', '*'))
        pats = [os.path.join(r, 'VC', 'Tools', 'MSVC', '14.28.*', 'bin', 'HostX64', 'x64', 'cl.exe') for r in roots]
    # a plain copy of the toolset folder (what msvc-wine extracts: Microsoft's own Windows binaries) works on every OS
    for r in ('~/msvc1428', os.path.join(CACHE, 'msvc1428')) + (() if WINDOWS else ('/opt/msvc1428', '/opt/msvc')):
        pats.append(os.path.join(os.path.expanduser(r), 'VC', 'Tools', 'MSVC', '14.28.*', 'bin', 'HostX64', 'x64', 'cl.exe'))
    for p in pats:
        for f in sorted(glob.glob(p)):
            yield f


def fetch_compiler():
    if WINDOWS:
        fail('no v14.28 toolset found. Visual Studio 2022 offers v142 only as 14.29, which does not reproduce the image. '
             'Either install Visual Studio Build Tools 2019 and add "MSVC v142 - VS 2019 C++ x64/x86 build tools '
             '(v14.28-16.9)" under Individual components, or put a copy of the 14.28 toolset folder at %%USERPROFILE%%\\msvc1428 '
             '(VC\\Tools\\MSVC\\14.28.*), or pass --cl <path to its cl.exe>; then run setup again')
    if not a.accept_msvc_license:
        fail('--fetch-compiler downloads Microsoft\'s Visual Studio Build Tools, which are under Microsoft\'s licence '
             '(https://visualstudio.microsoft.com/license-terms/). Read it, then add --accept-msvc-license')
    for tool in ('msiextract',):
        if not shutil.which(tool):
            fail('%s is missing: install msitools (Debian/Ubuntu: sudo apt install msitools)' % tool)
    os.makedirs(CACHE, exist_ok=True)
    mw = os.path.join(CACHE, 'msvc-wine')
    if not os.path.isdir(mw):
        subprocess.run(['git', 'clone', '-q', '--depth', '1', 'https://github.com/mstorsjo/msvc-wine', mw], check=True)
    dest = os.path.join(CACHE, 'msvc1428')
    print('   downloading the v14.28 toolset and Windows SDK 10.0.19041 into %s (about 1 GB)...' % dest)
    r = subprocess.run([sys.executable, os.path.join(mw, 'vsdownload.py'), '--major', '16', '--accept-license',
                        '--msvc-version', '16.9', '--sdk-version', '10.0.19041', '--architecture', 'x64', '--host-arch', 'x64',
                        '--with-atl', 'no', '--with-mfc', 'no', '--with-asan', 'no', '--cache', os.path.join(CACHE, 'vs-cache'),
                        '--dest', dest])
    if r.returncode:
        fail('the download failed; run setup again to resume')


cl = a.cl or (old.get('cl') if old.get('cl') and os.path.exists(old['cl']) else None) or next(candidates(), None)
if not cl and a.fetch_compiler:
    fetch_compiler()
    cl = next(candidates(), None)
if not cl:
    hint = ('install it with the Visual Studio Installer: Modify > Individual components > "MSVC v142 - VS 2019 C++ '
            'x64/x86 build tools (v14.28-16.9)"') if WINDOWS else \
           'run setup with --fetch-compiler --accept-msvc-license (needs wine64 and msitools), or pass --cl'
    fail('the v14.28 compiler was not found: ' + hint)
cl = os.path.abspath(os.path.expanduser(cl))
bad = [f for f, h in pins.items() if not os.path.exists(os.path.join(os.path.dirname(cl), f))
       or sha256(os.path.join(os.path.dirname(cl), f)) != h]
if bad and not a.allow_unpinned:
    fail('these files in %s do not match build/toolchain.sha256: %s. Use the exact v14.28 (16.9) toolset '
         '(or --allow-unpinned to try anyway; your matches may then not reproduce for others)' % (os.path.dirname(cl), ', '.join(bad)))
settings = dict(image=image, cl=cl, name=None, runner='native' if WINDOWS else 'wine')
if not WINDOWS:
    wine = a.wine or old.get('wine') or next((w for w in ('/usr/lib/wine/wine64', shutil.which('wine64'), shutil.which('wine'))
                                              if w and os.path.exists(w)), None)
    if not wine:
        fail('wine (64-bit) is not installed: Debian/Ubuntu  sudo apt install wine64 ; macOS  brew install --cask wine-stable')
    settings.update(wine=wine, wineprefix=os.path.abspath(os.path.expanduser(old.get('wineprefix') or a.wineprefix)))
    # wine's preloader crashes under some MALLOC_* settings: the tools always run it with a minimal environment
    env = {'HOME': os.path.expanduser('~'), 'PATH': '/usr/bin:/bin', 'WINEDEBUG': '-all', 'WINEPREFIX': settings['wineprefix']}
    cmd = [wine, cl]
else:
    env, cmd = dict(os.environ), [cl]
r = subprocess.run(cmd, env=env, capture_output=True, text=True, errors='replace')
m = re.search(r'Version (\d+\.\d+\.\d+)(?:\.\d+)? for x64', r.stdout + r.stderr)
if not m:
    fail('cl.exe did not run:\n' + (r.stdout + r.stderr)[-600:])
if m.group(1) not in CFG['toolchain']['accepted_cl_versions']:
    fail('cl.exe is %s; this project needs %s' % (m.group(1), ' or '.join(CFG['toolchain']['accepted_cl_versions'])))
settings['cl_version'] = m.group(1)
ok('cl %s%s at %s' % (m.group(1), '' if not bad else ' (UNPINNED: %s differ)' % ', '.join(bad), cl))

# 4 ---------------------------------------------------------------------------------------------------------------
step('D2MOO (the naming reference)')
d2moo = os.path.expanduser('~/refs/D2MOO')
if a.no_d2moo:
    ok('skipped')
elif os.path.isdir(os.path.join(d2moo, 'source')):
    ok(d2moo)
else:
    os.makedirs(os.path.dirname(d2moo), exist_ok=True)
    r = subprocess.run(['git', 'clone', '-q', '--depth', '1', 'https://github.com/ThePhrozenKeep/D2MOO', d2moo])
    print('   ' + ('ok: cloned to ' + d2moo if not r.returncode else 'could not clone D2MOO; clone it yourself to ' + d2moo))

step('Iblis-Codex (byte-verified 1.14d sources, the body reference)')
codex = os.path.expanduser('~/refs/Iblis-Codex')
if a.no_d2moo:
    ok('skipped')
elif os.path.isdir(os.path.join(codex, 'Source')):
    subprocess.run(['git', '-C', codex, 'pull', '-q', '--ff-only'])
    ok(codex)
else:
    r = subprocess.run(['git', 'clone', '-q', '--depth', '1', 'https://github.com/CaptainLegbreak/iblis-codex', codex])
    print('   ' + ('ok: cloned to ' + codex if not r.returncode else
                   'could not clone Iblis-Codex (ask the owner for access); briefs will work without it'))

# 5 ---------------------------------------------------------------------------------------------------------------
step('your settings')
name = a.name or old.get('name')
if not name:
    gitname = subprocess.run(['git', 'config', 'user.name'], capture_output=True, text=True).stdout.strip()
    name = ask('your contributor name', re.sub(r'\W+', '', gitname.lower()) or None)
settings['name'] = re.sub(r'[^\w.-]+', '', name)
json.dump(settings, open(SETTINGS, 'w'), indent=1)
ok('%s (name: %s)' % (SETTINGS, settings['name']))

# 6 ---------------------------------------------------------------------------------------------------------------
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import common   # noqa: E402  (reads the settings just written)
step('the toolset\'s headers (<new>, <utility>, <intrin.h>, <cstring>, ...)')
pin = CFG['toolchain'].get('system_headers', {})
dirs = common.system_includes()
need = {'include': 'new', 'ucrt': 'string.h', 'shared': 'sal.h', 'um': 'winnt.h'}
found = {os.path.basename(d): d for d in dirs}
missing = [k for k in need if k not in found or (os.path.isabs(found[k]) and os.path.isdir(os.path.dirname(found[k]))
                                                 and not os.path.exists(os.path.join(found[k], need[k])))]
if pin and missing:
    fail('the toolset\'s headers were not found (%s): units may #include them, so every machine compiles against MSVC '
         '%s/include and Windows SDK %s (ucrt, shared, um). Install the SDK beside the toolset (the cloud bootstrap '
         'does) or in Program Files.' % (', '.join(missing), pin.get('msvc'), pin.get('windows_sdk')))
ok('MSVC %s and Windows SDK %s headers' % (pin.get('msvc'), pin.get('windows_sdk')) if pin else 'not used')

step('self-test: recompile a verified function')
import match    # noqa: E402
matched = os.path.join(ROOT, 'queue', 'matched')
tests = sorted(d for d in (os.listdir(matched) if os.path.isdir(matched) else []) if os.path.isdir(os.path.join(matched, d)))
if not tests:
    print('   no verified function to test against yet: skipped')
else:
    t = tests[0]
    tmp = tempfile.mkdtemp(prefix='iblis-selftest-')
    shutil.copy(os.path.join(matched, t, 'candidate.cpp'), tmp)
    res = match.run(common.va_key(t), os.path.join(tmp, 'candidate.cpp'), common.Image(image), log=False)
    shutil.rmtree(tmp, ignore_errors=True)
    if res['status'] != 'EQUAL':
        fail('the self-test did not reproduce %s (%s): %s' % (res.get('target', t), res['status'], (res['problems'] or [''])[0]))
    ok('%s %s reproduced byte for byte' % (common.va_key(t), res['target']))

print('\nAll set. Next:  python tools/claim.py   then read AGENTS.md (or CONTRIBUTING.md) for the loop.')
