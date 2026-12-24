#!/bin/bash
cd /home/claude/iblis-2r; export TZ=UTC IBLIS_CHAT=2r-l12x; unset TMPDIR
W="1408D3490 1408D4480 1408D5680 1408D66B0 1408D6EE0 1408D5280"
python3 tools/claim.py --chat 2r-l12x --va $(printf '0x0000000%s ' $W) 2>&1 | grep -E "claimed|left out|holds" | cut -c1-140
for v in $W; do mkdir -p work/$v; cp /mnt/project-files/d2r/lane12/needs-dropped-args/$v.cpp work/$v/candidate.cpp; done
