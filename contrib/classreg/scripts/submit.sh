#!/bin/bash
cd /home/claude/iblis-2r; export IBLIS_CHAT=2r-l11q; ok=()
mine=$(python3 tools/claim.py --mine --chat 2r-l11q)
for v in "$@"; do echo "$mine" | grep -q "^  0x0000000$v " || { echo "NOT CLAIMED $v: not submitted"; continue; }; python3 - $v <<'P' && ok+=(0x$v)
import json,sys
sys.path.insert(0,'tools'); import ltcg
r=json.load(open('work/%s/last_compare.json'%sys.argv[1])); g=r['status']=='EQUAL' and r['build']=='unit'
R=ltcg.reviewed()
for x in r['ltcg']:
    c=int(str(x['callee']),16)
    if x['argument']-1 not in R.get(c,()): g=False; print('UNREVIEWED ARG',x['callee'],x['argument'])
print(sys.argv[1],r['status'],r['build'],'ltcg',[(x['callee'][-9:],x['argument']-1) for x in r['ltcg']],'home',r['homeslot'],'pgo',len(r['pgo'])); sys.exit(0 if g else 1)
P
done
[ ${#ok[@]} -gt 0 ] && python3 tools/submit.py ${ok[@]} 2>&1 | grep -v '^submitted' | tail -5
