"""lists released functions whose note says they are EQUAL but for an unused argument that is not on the list yet"""
import json,os,re,glob
T={k[-9:].upper():set(v['dropped']) for k,v in json.load(open('build/ltcg_dropped_args.json'))['callees'].items()}
want={};n=0
for v in os.listdir('queue/attempted'):
    if any(os.path.isdir(f'queue/{q}/{v}') for q in('matched','submitted')): continue
    try: h=json.load(open(f'queue/attempted/{v}/history.json'))
    except Exception: continue
    for x in h[-3:]:
        r=(x.get('reason') or '')+' '+(x.get('last_problem') or '')
        for m in re.finditer(r'arguments? ([\d, and]+?) of (?:callee )?0x0*(14[0-9A-Fa-f]{7})',r):
            a={int(i) for i in re.findall(r'\d+',m[1])}; c=m[2].upper(); left=a-T.get(c,set())
            if a: want.setdefault((c,tuple(sorted(a))),set()).add((v,'NEW' if left else 'IN TABLE'))
for (c,a),vs in sorted(want.items(),key=lambda x:-len(x[1])): print(c,a,sorted(vs))
print(len(want))
