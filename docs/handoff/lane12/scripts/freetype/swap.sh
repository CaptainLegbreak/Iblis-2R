#!/bin/bash
# swap.sh: hand back the six that wait for table entries, claim + match the given VAs
cd /home/claude/iblis-2r; export TZ=UTC IBLIS_CHAT=2r-l12x; unset TMPDIR
W="1408D3490 1408D4480 1408D5680 1408D66B0 1408D6EE0 1408D5280"
for v in $W; do echo "0x0000000$v untried: waits for a table entry; claimed again in a minute"; done > work/releases.txt
python3 tools/release.py --chat 2r-l12x --batch work/releases.txt 2>&1 | tail -1 | cut -c1-120
/root/go7.sh "$@" 2>&1 | grep -v "^ .*stands" | cut -c1-150
