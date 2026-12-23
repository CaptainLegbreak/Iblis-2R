#!/bin/bash
# one.sh VA... : claim (also a function this chat attempted before), match work/VA/ok.cpp, submit, one at a time
cd /home/claude/iblis-2r; export IBLIS_CHAT=2r-l13k; unset TMPDIR
for v in "$@"; do python3 tools/claim.py --mine --chat 2r-l13k | grep -q $v || python3 tools/claim.py --chat 2r-l13k --va 0x0000000$v 2>&1 | grep -E "still holds|not |refus" ; /root/s/sub.sh $v=ok; /root/s/submit.sh $v | tail -1; done
