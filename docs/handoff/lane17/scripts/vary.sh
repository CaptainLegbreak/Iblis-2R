#!/bin/bash
f=$(realpath "$2"); cd /home/claude/iblis-2r; env -u TMPDIR python3 contrib/vary.py "$1" "$f" ${3:-400}
