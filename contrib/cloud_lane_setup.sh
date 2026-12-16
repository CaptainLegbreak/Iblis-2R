#!/bin/bash
# Sets up one matching lane in a fresh Linux cloud sandbox, everything under Wine, nothing on a desktop machine.
# Works with the pinned image (d2r95032.pe) and with the owner's D2R-decoded-analysis.exe, as the .exe or as the .zip
# that holds it (Drive is not reachable from these sandboxes: the owner attaches the file to the lane's chat).
#
#   IBLIS_ACCEPT_MSVC_LICENSE=1 contrib/cloud_lane_setup.sh <image .pe/.exe/.zip> <contributor-name>
#
# IBLIS_ACCEPT_MSVC_LICENSE=1 says the owner has accepted Microsoft's Visual Studio Build Tools licence for this
# download (https://visualstudio.microsoft.com/license-terms/). Without it the script stops before downloading.
#
# 1. installs wine64, msitools, 7zip and capstone;
# 2. stages the image at ~/image/d2r95032.pe (unzipping a .zip into a new empty folder first);
# 3. pinned hash: runs tools/setup.py as usual. Other hash (the decoded-analysis layout): downloads the v14.28
#    toolset with msvc-wine, checks build/toolchain.sha256, writes ~/.iblis-2r.json and clones D2MOO and
#    Iblis-Codex itself (tools/setup.py refuses an image with another hash), then proves the image with
#    contrib/check_image.py: setup's self-test function plus 50 random verified functions must reproduce.
# Re-run it any time; the toolset download (about 2.5 GB unpacked) is cached in ~/.cache/iblis-2r.
set -euo pipefail
cd "$(dirname "$0")/.."
SRC=${1:?image: d2r95032.pe, D2R-decoded-analysis.exe or the .zip holding it}
NAME=${2:?contributor name, e.g. claude-cloud-c2}
CACHE=${IBLIS_CACHE:-$HOME/.cache/iblis-2r}
WINEPREFIX_DIR=$HOME/.wine-iblis
unset TMPDIR   # wine crashes with "free(): invalid pointer" when TMPDIR is set in these sandboxes

echo "== packages"
need=()
[ -x /usr/lib/wine/wine64 ] || command -v wine64 >/dev/null || need+=(wine64)
command -v msiextract >/dev/null || need+=(msitools)
command -v 7z >/dev/null || need+=(p7zip-full)
if [ ${#need[@]} -gt 0 ]; then
    apt-get update -q >/dev/null 2>&1 || true
    apt-get install -y -q "${need[@]}" >/dev/null
fi
python3 -c "import capstone" 2>/dev/null || pip install -q --break-system-packages capstone
WINE=/usr/lib/wine/wine64; [ -x "$WINE" ] || WINE=$(command -v wine64)

echo "== image"
mkdir -p "$HOME/image"
IMG=$HOME/image/d2r95032.pe
case "$SRC" in
    *.zip|*.ZIP)
        X=$(mktemp -d "$HOME/image-unzip-XXXXXX")
        python3 -I -c "import sys,zipfile; z=zipfile.ZipFile(sys.argv[1]); n=[i for i in z.namelist() if i.lower().endswith(('.exe','.pe')) and '/' not in i and '..' not in i]; assert len(n)==1, n; z.extract(n[0], sys.argv[2]); print(n[0])" "$SRC" "$X" > "$X.name"
        mv "$X/$(cat "$X.name")" "$IMG"; rm -rf "$X" "$X.name";;
    *) cp "$SRC" "$IMG";;
esac
WANT=$(python3 -c "import json; print(json.load(open('build/config.json'))['image']['sha256'])")
HAVE=$(sha256sum "$IMG" | cut -d' ' -f1)
echo "   $IMG sha256 $HAVE"

if [ "${IBLIS_ACCEPT_MSVC_LICENSE:-}" != 1 ]; then
    echo "stop: set IBLIS_ACCEPT_MSVC_LICENSE=1 once the owner has accepted Microsoft's Build Tools licence" >&2
    exit 2
fi

if [ "$HAVE" = "$WANT" ]; then
    echo "== pinned image: tools/setup.py"
    python3 tools/setup.py --yes --image "$IMG" --name "$NAME" --fetch-compiler --accept-msvc-license
    exit 0
fi

echo "== image is not the pinned d2r95032.pe: checking it is build 95032"
python3 -I - "$IMG" <<'PY'
import struct, sys
d = open(sys.argv[1], 'rb').read(4096)
pe = struct.unpack_from('<I', d, 0x3c)[0]
ts = struct.unpack_from('<I', d, pe + 8)[0]; soi = struct.unpack_from('<I', d, pe + 24 + 56)[0]
assert (ts, soi) == (0x6AD81202, 0x0279C000), 'not build 95032: timestamp %#x, size of image %#x' % (ts, soi)
print('   PE timestamp %#x, size of image %#x: build 95032' % (ts, soi))
PY

echo "== compiler (MSVC v14.28 via msvc-wine)"
CL=$(ls "$CACHE"/msvc1428/VC/Tools/MSVC/14.28.*/bin/HostX64/x64/cl.exe 2>/dev/null | head -1 || true)
if [ -z "$CL" ]; then
    mkdir -p "$CACHE"
    [ -d "$CACHE/msvc-wine" ] || git clone -q --depth 1 https://github.com/mstorsjo/msvc-wine "$CACHE/msvc-wine"
    python3 "$CACHE/msvc-wine/vsdownload.py" --major 16 --accept-license --msvc-version 16.9 --sdk-version 10.0.19041 \
        --architecture x64 --host-arch x64 --with-atl no --with-mfc no --with-asan no \
        --cache "$CACHE/vs-cache" --dest "$CACHE/msvc1428" > "$CACHE/vsdownload.log" 2>&1
    CL=$(ls "$CACHE"/msvc1428/VC/Tools/MSVC/14.28.*/bin/HostX64/x64/cl.exe | head -1)
fi
D=$(dirname "$CL")
grep -v '^#' build/toolchain.sha256 | while read -r h f; do
    [ -z "$h" ] && continue
    [ "$(sha256sum "$D/$f" | cut -d' ' -f1)" = "$h" ] || { echo "error: $f does not match build/toolchain.sha256" >&2; exit 2; }
done
env -i HOME="$HOME" PATH=/usr/bin:/bin WINEDEBUG=-all WINEPREFIX="$WINEPREFIX_DIR" "$WINE" "$CL" 2>&1 | head -1

echo "== references"
mkdir -p "$HOME/refs"
[ -d "$HOME/refs/D2MOO/source" ] || git clone -q --depth 1 https://github.com/ThePhrozenKeep/D2MOO "$HOME/refs/D2MOO"
[ -d "$HOME/refs/Iblis-Codex/Source" ] || git clone -q --depth 1 https://github.com/CaptainLegbreak/iblis-codex "$HOME/refs/Iblis-Codex"

echo "== settings"
python3 - "$IMG" "$CL" "$NAME" "$WINE" "$WINEPREFIX_DIR" <<'PY'
import json, os, sys
img, cl, name, wine, prefix = sys.argv[1:]
s = dict(image=img, cl=cl, name=name, runner='wine', wine=wine, wineprefix=prefix, cl_version='19.28.29924')
json.dump(s, open(os.path.expanduser('~/.iblis-2r.json'), 'w'), indent=1)
print('   ~/.iblis-2r.json (name: %s)' % name)
PY

echo "== self-test: recompile verified functions against this image"
python3 contrib/check_image.py "${IBLIS_IMAGE_CHECK:-50}"
python3 tools/board.py --open 10
