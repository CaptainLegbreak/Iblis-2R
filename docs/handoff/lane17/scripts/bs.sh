#!/bin/bash
# bs.sh VA...: brief + disassembly without assert tails
cd /home/claude/iblis-2r; for v in "$@"; do python3 tools/brief.py 0x$v >/dev/null; python3 /home/user/s/b.py $v; done 2>/dev/null | cut -c1-110 | grep -v "^ATT\|: matched, source\|FOG_" | awk '/call 0x1407c0760/{skip=7} skip>0{skip--; next} {print}' | sed '/agent(s) attempted/,/^=====/{/^=====/!d}'
