#!/bin/bash
# w1.sh VA FILE [secs] [jobs]: walk one source; winner to /root/x/w/VA.best.cpp
cd /home/claude/iblis-2r; unset TMPDIR; export IBLIS_CHAT=2r-l12x TZ=UTC
O=/root/x/w/one_$1.jsonl; rm -f $O
SRC=$2 SECS=${3:-90} JOBS=${4:-2} timeout 175 python3 contrib/permute/walk.py $1 $O 2>&1 | grep -- "->" | cut -c1-260
python3 - $1 $O <<'P'
import json,sys
R=sorted((json.loads(l) for l in open(sys.argv[2])),key=lambda r:r['best'] if r['best'] is not None else 9e9)
if R and R[0]['src']: open('/root/x/w/%s.best.cpp'%sys.argv[1],'w').write(R[0]['src'])
P
