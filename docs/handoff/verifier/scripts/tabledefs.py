# For the reviewed table: signature of each callee's verified definition (from its matched source) for those the registry does not hold, and which matched/submitted functions rely on each entry.
import json, os, re, glob, collections
r=json.load(open('build/registry.json'))['functions']; t=json.load(open('build/ltcg_dropped_args.json'))['callees']
use=collections.defaultdict(set)
for q in ('matched','submitted'):
    for f in glob.glob('queue/%s/*/result.json'%q):
        try: d=json.load(open(f))
        except ValueError: continue
        for x in d.get('ltcg') or []:
            use[(int(x['callee'],16),(x.get('argument') or 0)-1)].add((q[0], f.split('/')[2]))
json.dump({'%X:%d'%k:sorted(v) for k,v in use.items()},open('/tmp/use.json','w'))
print('results relying on any entry:', len({v for s in use.values() for v in s}))
ap=json.load(open('/home/claude/approved_args.json'))
un=[(k,v) for k,v in use.items() if k[1] not in ap.get('0x%016X'%k[0],[])]
print('entries used by recorded matches but not in the reviewed table:', len(un), 'entries', len({b for _,v in un for a,b in v if a=='m'}),'matched')
for k in t:
    if 'definition' in ((r.get(k) or {}).get('source') or ''): continue
    m='queue/matched/%X/candidate.cpp'%int(k,16)
    if not os.path.exists(m): continue
    L=open(m).read().split('\n')
    for i,l in enumerate(L):
        if re.match(r'\s*//\s*0x0*%X\b'%int(k,16),l,re.I): print(k,t[k]['dropped'],'|',l.strip()[:80],'|',' '.join(x.strip() for x in L[i+1:i+4])[:230]); break
for v,i in ((0x140F6BC30,2),(0x1412E92D0,2),(0x140374940,2),(0x140CA0B30,2),(0x14130EB70,2),(0x1413ADCC0,2)): print(hex(v),i,sorted(use[(v,i)]), 'evidence:',t['0x%016X'%v].get('evidence','')[:260])
