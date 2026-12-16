#!/usr/bin/env bash
# One read-only Linux cloud pilot. Requires wine64, msitools, git, curl and python3-venv.
# Run with --accept-msvc-license only after accepting the Microsoft Build Tools terms.
# Optional input: IBLIS_D2R_DRIVE_ID as a CI secret, or a staged image as argument 2.
# Two exact file identities are recognized, as documented on main and in PR #2.
# An EQUAL self-test and verified byte comparisons are mandatory. No queue writes.
set +x
set -euo pipefail
umask 077
unset TMPDIR
if [[ ${1:-} != --accept-msvc-license || $# -gt 2 ]]; then
    echo 'Usage: bash contrib/wine_pilot.sh --accept-msvc-license [staged-image]' >&2
    exit 2
fi
drive_id=${IBLIS_D2R_DRIVE_ID:-}
unset IBLIS_D2R_DRIVE_ID
input=${2:-}
if [[ -n $input ]]; then input=$(realpath -e "$input"); fi
cd "$(dirname "$0")/.."
scratch=$(mktemp -d /tmp/iblis-wine.XXXXXXXX)
trap 'rm -rf -- "$scratch"' EXIT
export HOME="$scratch/home" PYTHONDONTWRITEBYTECODE=1
mkdir -p "$HOME"
if [[ -z $input && -n $drive_id ]]; then
    [[ $drive_id =~ ^[A-Za-z0-9_-]+$ ]] || { echo 'Invalid Drive ID' >&2; exit 2; }
    if printf 'url = "https://drive.usercontent.google.com/download?id=%s&export=download&confirm=t"\n' "$drive_id" |
       curl --config - --silent --fail --location --proto '=https' --max-time 120 --max-filesize 67108864 --output "$scratch/input.pe"
    then
        input="$scratch/input.pe"
    else
        echo 'Drive download failed. Continuing with the compiler test only.' >&2
    fi
fi
unset drive_id
python3 -m venv "$scratch/env"
source "$scratch/env/bin/activate"
python3 -m pip install -q capstone==5.0.6
mw=38ecd7f1e1d8a0d247e68e1c35499ae089b4fe02
git init -q "$scratch/fetcher"
git -C "$scratch/fetcher" fetch --quiet --depth 1 https://github.com/mstorsjo/msvc-wine.git "$mw"
git -C "$scratch/fetcher" checkout --quiet --detach "$mw"
python3 "$scratch/fetcher/vsdownload.py" --major 16 --accept-license \
    --msvc-version 16.9 --sdk-version 10.0.19041 --architecture x64 --host-arch x64 \
    --with-atl no --with-mfc no --with-asan no --cache "$scratch/msvc-cache" --dest "$HOME/msvc1428"

python3 - "$input" <<'PY'
import collections
import hashlib
import json
import os
import random
from pathlib import Path
import shutil
import struct
import subprocess
import sys
import tempfile

sys.path.insert(0, 'tools')
import common
import match

home = Path.home()
image = Path(sys.argv[1]) if sys.argv[1] else None
pin = common.CFG['image']
# PR #2 documents this exact build 95032 analysis layout. No changes to the project pins.
analysis_sha = 'befa2da00594b25c24c1b89c5a5d113444d76c9ebda483ac87edd503e4696b88'
digest = common.sha256(image) if image and image.is_file() else None
canonical = digest == pin['sha256']
compiler, = (home / 'msvc1428').glob('VC/Tools/MSVC/14.28.*/bin/HostX64/x64/cl.exe')
for line in Path('build/toolchain.sha256').read_text().splitlines():
    if line.strip() and not line.startswith('#'):
        expected, name = line.split()
        if common.sha256(compiler.parent / name) != expected:
            sys.exit('Compiler pin mismatch: ' + name)
print('All compiler pins verified', flush=True)

if canonical:
    subprocess.run([sys.executable, 'tools/setup.py', '--yes', '--name', 'wine-pilot',
                    '--image', str(image), '--cl', str(compiler), '--no-d2moo'], check=True)
    if common.settings()['runner'] != 'wine':
        sys.exit('Wine is required')
    print('Canonical image and stock Wine self-test passed', flush=True)
else:
    # Keep this diagnostic separate from all real contributor profiles.
    wine = '/usr/lib/wine/wine64'
    if not Path(wine).is_file():
        wine = shutil.which('wine64') or shutil.which('wine')
    if not wine:
        sys.exit('Missing 64-bit Wine')
    Path(common.SETTINGS).write_text(json.dumps(dict(
        name='wine-pilot', runner='wine', wine=wine, wineprefix=str(home / 'prefix'),
        cl=str(compiler), image=str(image) if digest == analysis_sha else ''
    )))

# Limit Wine startup overhead across this job's function comparisons.
server = Path('/usr/lib/wine/wineserver64')
if server.exists():
    prefix = common.settings()['wineprefix']
    Path(prefix).mkdir(exist_ok=True, mode=0o700)
    subprocess.run([str(server), '-p90'], env=dict(os.environ, WINEPREFIX=prefix), check=False)

class MissingImage(Exception):
    pass

class CompileOnly:
    # match.run compiles and parses COFF first. Stop at its first request for PE data.
    @property
    def dirs(self):
        raise MissingImage

if canonical or digest == analysis_sha:
    img = common.Image(image)
    pe = struct.unpack_from('<I', img.d, 60)[0]
    machine, _, stamp = struct.unpack_from('<HHI', img.d, pe + 4)
    base = struct.unpack_from('<Q', img.d, pe + 48)[0]
    size = struct.unpack_from('<I', img.d, pe + 80)[0]
    fields = (machine, stamp, base, size)
    print('PE machine, timestamp, base, image size:', *(hex(n) for n in fields))
    expected = (0x8664, int(pin['pe_timestamp'], 16), int(pin['image_base'], 16), int(pin['size_of_image'], 16))
    if fields != expected:
        sys.exit('PE identity differs from build 95032. No match attempted.')
    print('Canonical image' if canonical else 'Analysis image only. Sample matches cannot prove full identity.')
else:
    if image:
        print('Download did not match either supported SHA-256. Check Drive access and the selected file.', flush=True)
    print('No recognized image. Only testing source compilation.', flush=True)
    img = CompileOnly()

# Reproduce the setup self-test and the first seven verified submissions from PR #2.
# Check 50 additional verified functions with a repeatable sample.
required = ['14002CA70', '1405C4480', '1405C4580', '1405C4680', '1405C4780',
            '1405C4880', '1405C4980', '1405C4A30']
others = sorted(p.name for p in Path('queue/matched').iterdir()
                if (p / 'candidate.cpp').is_file() and p.name not in required)
cases = required + random.Random(1).sample(others, 50)
counts = collections.Counter()
for va in cases:
    path = Path('queue/matched') / va
    result = json.loads((path / 'result.json').read_text())
    if result['status'] != 'MATCHED' or result.get('va') != common.va_key(va):
        sys.exit('Missing verifier record at ' + va)
    source = (path / 'candidate.cpp').read_bytes()
    lf = source.replace(b'\r\n', b'\n')
    ids = {hashlib.sha256(x).hexdigest() for x in (source, lf, lf.replace(b'\n', b'\r\n'))}
    if result.get('source_sha256') not in ids:
        if va in required:
            sys.exit('Required source identity check failed at ' + va)
        print('Archived source hash differs; recompiling current verified source', va, flush=True)
    with tempfile.TemporaryDirectory(dir=home) as folder:
        src = shutil.copy(path / 'candidate.cpp', folder)
        try:
            outcome = match.run(common.va_key(va), src, img, log=False)
        except MissingImage:
            obj = common.Obj(str(Path(src).with_suffix('.obj')))
            if not any(common.undecorate_base(f['name']) == result['target'] for f in obj.functions()):
                sys.exit('Compiler did not emit the expected function')
            print('Wine compiled', va, 'and the COFF object contains the expected function.', flush=True)
            sys.exit('Image comparison pending. Stage the build image or set IBLIS_D2R_DRIVE_ID as a CI secret.')
        status = outcome['status']
        print(va, status, flush=True)
        counts[status] += 1
        if status == 'EQUAL' and common.va_key(va) in outcome['functions_verified']:
            continue
        # As in PR #2, INCONSISTENT on archived sources means equal bytes with a
        # source consistency issue. Never accept it for the self-test or a new match.
        if va not in required and status == 'INCONSISTENT':
            continue
        sys.exit('Comparison failed at ' + va)
print('Verified sample results:', dict(counts))
print('Wine image diagnostic passed. No functions claimed or submitted.')
PY

if [[ ${IBLIS_MATCH_FRESH:-0} = 1 ]]; then
    [[ ${GITHUB_ACTIONS:-} = true && -d matching/.git ]] || exit 2
    script="$PWD/contrib/fresh_siblings.py"
    cd matching
    git config user.name "github-actions[bot]"
    git config user.email "41898282+github-actions[bot]@users.noreply.github.com"
    mkdir -p "$HOME/refs"
    git clone -q --depth 1 https://github.com/ThePhrozenKeep/D2MOO "$HOME/refs/D2MOO"
    git clone -q --depth 1 https://github.com/CaptainLegbreak/Iblis-Codex "$HOME/refs/Iblis-Codex"
    python3 -u "$script"
fi
