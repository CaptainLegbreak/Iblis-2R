#!/bin/bash
# sm.sh VA... : claim 7, logged match (4 parallel), check status+build, submit
cd /home/claude/iblis-2r; export IBLIS_CHAT=2r-l23w; unset TMPDIR
python3 tools/claim.py --chat 2r-l23w --va $(printf '0x%s ' "$@") > /tmp/claim.txt 2>&1; grep -E "^claimed |cannot|refused:|^Error|held by|is (matched|submitted|claimed)" /tmp/claim.txt | cut -c1-200
printf '%s\n' "$@" | xargs -P 4 -I{} sh -c 'python3 tools/match.py 0x{} > /tmp/fin_{}.txt 2>&1'
/root/s/submit.sh "$@"
