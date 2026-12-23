import json,sys,os,re,glob
os.chdir('/home/claude/iblis-2r'); sys.path.insert(0,'tools')
from common import *
F=functions(); seen=set(open('/home/claude/exp/rej_seen').read().split()) if os.path.exists('/home/claude/exp/rej_seen') else set()
E=[]
for f in glob.glob('/home/claude/exp/rej_out.*')+glob.glob('/home/claude/exp/rej_done*'):
    for l in open(f):
        if re.match(r'\w+ EQUAL',l): E.append((l[:9],l[:20].split()[2] if len(l.split())>2 else ''))
for v,b in sorted(set(E)):
    if v in seen: continue
    seen.add(v)
    st=F.get('0x0000000'+v,{}).get('state') if isinstance(F,dict) else ''
    if st in('middleware','protected','missing'): print(v,st); continue
    h=json.load(open(f'queue/attempted/{v}/history.json')); s=open(f'queue/attempted/{v}/best.cpp').read()
    fl=[w for w in ('volatile','_ReadWriteBarrier','__restrict','noalias','optimize','opt:s','VanishingLoop','ltcg') if w in s]
    print(v,st,b,len(s),h[-1].get('chat'),h[-1].get('released'),'|',str(h[-1].get('last_problem'))[:200],'|',str(h[-1].get('reason'))[:200],fl)
open('/home/claude/exp/rej_seen','w').write(' '.join(seen))
