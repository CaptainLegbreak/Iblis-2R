#!/bin/bash
# usage: shape.sh HEXVA...  -> one line per function with the assert blocks filtered out
cd /home/claude/iblis-2r
for va in "$@"; do python3 tools/brief.py 0x0000000$va >/dev/null 2>&1; echo "== $va $(grep -m1 '^| size' work/$va/BRIEF.md | tr -s ' |' ' ')"; awk '/^```$/{f=!f;next} f' work/$va/BRIEF.md | grep -v "FOG_\|r9d, r9d\|mov r8, rax *$\|lea ecx, \[r9 + 6\]\|0xffffffff\|runtime exit\|int3" | cut -c19-75 | tr -s ' ' | paste -sd'|' | cut -c1-1500; done
