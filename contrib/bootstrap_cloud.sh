#!/bin/bash
# One command for a fresh Linux cloud session (an AI agent's sandbox), after the owner has staged the image there and
# approved downloading Microsoft's compiler under its licence. Run from the repo root:
#
#   contrib/bootstrap_cloud.sh <d2r91923.exe, or d2r91923.7z.001 with .002 beside it> [contributor-name]
#
# Installs wine64, msitools and capstone if missing, downloads the v14.28 toolset with msvc-wine (about 1 GB, cached
# in ~/.cache/iblis-2r), clones D2MOO and Iblis-Codex, writes the settings and runs the self-test.
set -e
cd "$(dirname "$0")/.."
IMG=${1:?path to d2r91923.exe or d2r91923.7z.001}; NAME=${2:-claude}
unset TMPDIR      # Wine crashes with the one these sandboxes set
apt_install() { sudo apt-get install -y -q "$@" >/dev/null 2>&1 || apt-get install -y -q "$@" >/dev/null 2>&1 || \
    { apt-get update -q >/dev/null 2>&1; apt-get install -y -q "$@" >/dev/null; }; }
case "$IMG" in *.7z.001)
    command -v 7z >/dev/null || apt_install p7zip-full || apt_install 7zip
    mkdir -p ~/image; 7z x -y -o"$HOME/image" "$IMG" >/dev/null; IMG=~/image/d2r91923.exe;;
esac
command -v wine >/dev/null || [ -x /usr/lib/wine/wine64 ] || apt_install wine64
command -v msiextract >/dev/null || apt_install msitools
python3 -c "import capstone" 2>/dev/null || pip install -q --break-system-packages capstone
python3 tools/setup.py --yes --image "$IMG" --name "$NAME" --fetch-compiler --accept-msvc-license
python3 tools/board.py --open 10
