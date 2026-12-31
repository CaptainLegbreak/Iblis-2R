# look.sh : one round's overview of what is new in the queue (counts, flags, forms that need a look)
S=/home/claude/scripts; cd /tmp; git -C boardrepo pull -q; python3 -P -I $S/review.py /tmp/boardrepo /home/claude/judged.json 2>&1 | tail -1; python3 -P $S/groups.py
python3 -P -I $S/vfields.py | grep -v "pn = &"; for f in emptyloop:2 restrict:7 barrier:2; do python3 -P -I $S/ctxflag.py ${f%:*} ${f#*:} | cut -c1-240; done
python3 - <<'P'
import json,re
d=json.load(open('/home/claude/judged.json')); a=json.load(open('/tmp/boardrepo/docs/handoff/verifier/state/approved_args.json'))
print('unpassed args',{(x['callee'],x['argument']-1,k) for k,v in d.items() for x in v['r'].get('ltcg') or [] if x['argument']-1 not in a.get(x['callee'],[])})
for k,v in d.items():
    if k!='140B580C0' and (v.get('warn') or v.get('two') or v.get('unrev') or v['r']['status']!='EQUAL' or 'selfstore' in str(v['flags'])): print('LOOK',k,v['r']['status'],v.get('warn'),v.get('two'),v.get('unrev'),[f for f in v['flags'] if f[0]=='selfstore'],v['r'].get('problems') if v['r']['status']!='EQUAL' else '')
P
python3 -P -I $S/oldback.py | cut -c1-300; (cd boardrepo/queue/submitted; grep -nE "non-original|trick|made up" */candidate.cpp | grep -v noalias | cut -c1-230 | head -40)
sed -n '/^## Open/,/^## Answered/p' boardrepo/docs/handoff/verifier-requests.md | md5sum
