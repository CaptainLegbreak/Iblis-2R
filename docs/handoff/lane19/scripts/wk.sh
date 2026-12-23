#!/bin/bash
# wk.sh NAME SECS JOBS VA...: background walk over /home/claude/new/VA.cpp; log /tmp/walk_NAME.log, results /tmp/wo_NAME.jsonl
n=$1; s=$2; j=$3; shift 3; cd /home/claude/iblis-2r
python3 - "$n" "$@" <<'P'
import sys,json
n=sys.argv[1]; v=sys.argv[2:]
open(f'/tmp/in_{n}.jsonl','w').write(''.join(json.dumps(dict(va=x,src=open(f'/home/claude/new/{x}.cpp').read(),best=0))+'\n' for x in v)); open(f'/tmp/wl_{n}','w').write('\n'.join(v)+'\n')
P
rm -f /tmp/wo_$n.jsonl
IN=/tmp/in_$n.jsonl JOBS=$j SECS=$s setsid nohup python3 contrib/permute/walk.py /tmp/wl_$n /tmp/wo_$n.jsonl > /tmp/walk_$n.log 2>&1 &
