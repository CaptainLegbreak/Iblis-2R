#!/bin/bash
# look.sh [SECONDS] : wait up to SECONDS for the next batch to end or the loop to stop, then show what changed: log, holds, unreviewed commits, table against my list
W=${1:-0}; L=/home/claude/verify_loop.log; n=$(grep -c " matched, \|nothing to verify\|STOPPED\|rc=" $L); t=0
while [ $t -lt $W ] && [ $(grep -c " matched, \|nothing to verify\|STOPPED\|rc=" $L) -eq $n ]; do sleep 5; t=$((t+5)); done
date -u +%T; tail -${2:-5} $L; pgrep -f verify_loop.sh >/dev/null || echo "LOOP NOT RUNNING"
cd /tmp/boardrepo; git fetch -q; git reset -q --hard origin/main
git ls-tree -r HEAD tools Source/Include Source/Proto build/config.json build/toolchain.sha256 build/library_functions.json | grep -v 'Source/Include/D2R/Structs.h' | diff /home/claude/reviewed_guard.txt - | grep '^[<>]'
python3 -I - <<'P'
import json
t=json.load(open('/tmp/boardrepo/build/ltcg_dropped_args.json'))['callees']; a=json.load(open('/home/claude/approved_args.json'))
u=[k for k,v in t.items() if set(v['dropped'])-set(a.get(k,[]))]; n=[k[-9:] for k in a if set(a[k])-set((t.get(k) or {'dropped':[]})['dropped'])]
if u: print('IN TABLE WITHOUT MY CHECK:',u)
if n: print('passed, not in table yet:',n)
h=json.load(open('/home/claude/held_now.json')); print('held:',len(h),dict(list(h.items())[:6]))
P
python3 -I /home/claude/scripts/counts.py /tmp/boardrepo
python3 -I /home/claude/scripts/regcheck.py /tmp/boardrepo HEAD
