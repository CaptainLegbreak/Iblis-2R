#!/bin/bash
# best plan variant per function: pab.sh VA…
cd /root/ftdl; python3 pa.py "$@" > /root/x/pa.txt 2>&1; python3 - <<'P'
import re; B={}
for l in open('/root/x/pa.txt'):
    m=re.match(r'(\w{9}) (\S+?)/(\d) (?:\((\d+), (\d+)\) (\d+)|(\w+.*))',l)
    if m:
        k=(m[1],m[2]); x=(int(m[4]),int(m[5]),int(m[6]),'v'+m[3]) if m[4] else (99999,m[7][:110]); B[k]=min(B.get(k,(1e9,)),x,key=lambda z:z[0])
for k,x in sorted(B.items()): print(*k,x)
P
