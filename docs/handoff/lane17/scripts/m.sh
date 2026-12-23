#!/bin/bash
# m.sh VA file.cpp : copy to work/VA/candidate.cpp and match --scratch, short verdict
f=$(realpath "${2:-/dev/null}"); cd /home/claude/iblis-2r; [ -n "$2" ] && cp "$f" work/$1/candidate.cpp
env -u TMPDIR IBLIS_CHAT=2r-l17k python3 tools/match.py 0x$1 --scratch > /tmp/sm_$1.log 2>&1; python3 /mnt/project-files/d2r/lane17/scripts/argcheck.py /tmp/sm_$1.log; grep -v '^(scratch' /tmp/sm_$1.log | cut -c1-400 | head -${3:-14}
