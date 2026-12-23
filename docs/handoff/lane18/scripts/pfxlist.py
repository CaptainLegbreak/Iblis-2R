import json,sys,os; sys.path.insert(0,'/home/claude/iblis-2r/tools'); os.chdir('/home/claude/iblis-2r'); import common
from workqueue import *
F=common.functions(); st=queue_state(); l16=set(open('/mnt/project-files/d2r/lane16/reads-141D38140.txt').read().split())
b={}
for f in('out','twin'):
    for l in open(f'/root/s/perm/{f}.jsonl'):
        r=json.loads(l)
        if r.get('best') is not None: b[r['va']]=min(b.get(r['va'],(9e9,))[0:1]+(r['best'],)),f,r.get('tw')
o=[]
for v,(s,f,t) in b.items():
    k='0x%016X'%int(v,16)
    if v in l16 or st.get(k,('',))[0] in('matched','submitted','claimed'): continue
    h=len(st[k][1]['history']) if k in st and st[k][1] and 'history' in st[k][1] else 0
    o.append((s,F[k]['size'],v,f,t,h))
o.sort()
hi=float(sys.argv[1]) if len(sys.argv)>1 else 8
for x in o:
    if x[0]<=hi: print(*x)
