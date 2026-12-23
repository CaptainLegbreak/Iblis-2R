#!/bin/bash
# pick.sh VA gen.py : compares every text of gen.py with the real tool
cd /home/claude/iblis-2r
n=$(VA=$1 python3 - $2 <<'P'
import sys
g=sys.argv[1]; sys.argv=['x']; ns={'__name__':'g'}; exec(open(g).read(),ns)
import os; os.makedirs('/tmp/pick',exist_ok=True)
for k,(l,t) in enumerate(zip(ns['LAB'],ns['TEXTS'])): open(f'/tmp/pick/{k}.cpp','w').write(t); open(f'/tmp/pick/{k}.lab','w').write(l)
print(len(ns['LAB']))
P
)
n=$(echo "$n" | tail -1)
for ((k=0;k<n;k++)); do cp /tmp/pick/$k.cpp work/$1/candidate.cpp; echo "== $(cat /tmp/pick/$k.lab): $(mm $1 | sed -n 2,4p | grep -v 'bodies not\|the bytes are' | cut -c1-240 | tr '\n' ' ')"; done
