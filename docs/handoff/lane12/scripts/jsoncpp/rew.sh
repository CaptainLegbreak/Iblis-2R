#!/bin/bash
# credit rework: claim, put the credited text in, logged match, submit
cd /home/claude/iblis-2r; export IBLIS_CHAT=2r-l12x TZ=UTC; unset TMPDIR
R=/mnt/project-files/d2r/lane12/freetype/recredit
for v in "$@"; do ls queue/claimed/$v.json >/dev/null 2>&1 || python3 tools/claim.py --chat 2r-l12x --rework 0x0000000$v 2>&1 | grep -i "refus\|not \|error"; cp $R/$v.cpp work/$v/candidate.cpp; done
/root/fin.sh "$@" 2>&1 | grep -v " EQUAL build= unit {}" | cut -c1-300; /root/sub.sh "$@" | tail -2
