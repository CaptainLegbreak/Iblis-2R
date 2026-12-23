#!/bin/bash
# scratch match + aligned diff if it differs
. /home/claude/s/env.sh
k=${1#0x}
o=$(timeout 100 python3 tools/match.py 0x$k --scratch 2>&1); echo "$o" | sed -n '2,16p' | cut -c1-${W:-260}
if echo "$o" | sed -n 2p | grep -q "DIFF"; then python3 /home/claude/s/cmp.py $k $3 | head -${2:-120}; fi
