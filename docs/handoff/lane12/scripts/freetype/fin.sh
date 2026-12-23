#!/bin/bash
# logged match; prints status and build kind
cd /home/claude/iblis-2r; export IBLIS_CHAT=2r-l12x TZ=UTC; unset TMPDIR
printf '%s\n' "$@" | xargs -P 4 -I{} sh -c 'python3 tools/match.py 0x{} 2>&1 | grep -v "bodies not\|scratch" | cut -c1-260 > /root/fin.{}'
for v in "$@"; do
 python3 - $v <<'P'
import json,sys; v=sys.argv[1]; r=json.load(open(f'work/{v}/last_compare.json')); print(v,r.get('status'),'build=',r.get('build'),{k:str(x)[:200] for k,x in r.items() if x and k in('homeslot','tlssched','pgo','ltcg','notes','partial','pgoflag')})
P
 grep -q "^EQUAL" /root/fin.$v || cat /root/fin.$v; grep -i "LTCG\|PGO\|home\|partial\|proved" /root/fin.$v; done
