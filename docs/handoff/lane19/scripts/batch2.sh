#!/bin/bash
# batch2.sh [-c] VA...: (-c: claim them first) logged match 4 at a time without the proved-args file, then one submit for all that are EQUAL unit builds
. /home/claude/s/env.sh
if [ "$1" = -c ]; then shift; C=1; fi
while [ $# -gt 0 ]; do
  g=("${@:1:7}"); shift ${#g[@]}
  if [ -n "$C" ]; then printf '0x%s\n' "${g[@]}" > /tmp/clist.txt; for v in "${g[@]}"; do cp work/$v/candidate.cpp /tmp/hold_$v.cpp; done
    timeout 170 python3 tools/claim.py --chat 2r-l19c --list /tmp/clist.txt --count 7 > /tmp/claim.log 2>&1; for v in "${g[@]}"; do cp /tmp/hold_$v.cpp work/$v/candidate.cpp; done; fi
  exec 9>/tmp/batch2.lock; flock 9
  mv build/ltcg_proved_args.json /tmp/proved.json
  printf '%s\n' "${g[@]}" | xargs -P4 -I{} sh -c 'timeout 100 python3 tools/match.py 0x{} > /tmp/lm_{}.txt 2>&1'
  mv /tmp/proved.json build/ltcg_proved_args.json; flock -u 9
  ok=()
  for v in "${g[@]}"; do if grep -E "volatile|ReadWriteBarrier|__restrict|opt:s" work/$v/candidate.cpp | grep -vqE "_Interlocked[A-Za-z0-9]*\("; then echo "$v HOLD volatile/barrier/restrict in the source"; continue; fi; r=$(sed -n 1p /tmp/lm_$v.txt); b=$(grep -o '"build": *"[a-z]*"' work/$v/last_compare.json)
    if [ "$r" = EQUAL ] && [ "$b" = '"build": "unit"' ] && ! grep -qi "compiled as retail was\|temporaries' flag\|partial" /tmp/lm_$v.txt; then ok+=(0x$v); else echo "$v HOLD $r $b"; sed -n 2,5p /tmp/lm_$v.txt | cut -c1-200; fi; done
  [ ${#ok[@]} -gt 0 ] && timeout 400 python3 tools/submit.py "${ok[@]}" 2>&1 | cut -c1-200
done
