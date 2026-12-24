#!/bin/bash
# Iblis 2R - contributor setup (Linux / macOS). Needs Python 3.9+, git, wine (64-bit) and msitools.
#   ./get-started.sh --image /path/to/d2r91923.exe                 (compiler already installed, e.g. ~/msvc1428)
#   ./get-started.sh --image ... --fetch-compiler --accept-msvc-license   (download it; read Microsoft's licence first)
set -e
cd "$(dirname "$0")"
python3 tools/setup.py "$@"
python3 tools/board.py --open 10
