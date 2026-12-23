#!/bin/bash
cd /home/claude/iblis-2r; export TZ=UTC IBLIS_CHAT=2r-l12x; unset TMPDIR
W="140944DC0 140945DB0 140946FB0 140947FE0 140948810 140946BB0"
python3 tools/claim.py --chat 2r-l12x --va $(printf '0x0000000%s ' $W) 2>&1 | grep -E "claimed|left out|holds" | cut -c1-140
for v in $W; do mkdir -p work/$v; cp /mnt/project-files/d2r/lane12/needs-dropped-args/$v.cpp work/$v/candidate.cpp; done
