"""symbol -> image address, from the relocations of every function whose bytes already agree"""
import os,sys
H=os.path.dirname(os.path.abspath(__file__));R=os.path.dirname(os.path.dirname(H));W=os.environ.get('PB_WORK',R+'/work/protobuf')   # see README.md
sys.path.insert(0,H)
import sys,json,collections,re
sys.path.insert(0,H)
from pbcmp import *
R=json.load(open(W+'/all.json'));B=W+'/'
want=collections.defaultdict(list)
for va,r in R.items():
    q=next((q for q in ('ltcg','loc','plain','read','inl','con','conS','locSC','locNC','locNS','mut','mutP','mutR') if r.get(q) and r[q][0]),None)
    if q: want[(M[F[va]['message']]['file'][:-6],q)].append((va,r[q][4]))
T=collections.defaultdict(lambda:collections.defaultdict(list))
for (f,q),l in want.items():
    o=Obj(B+'obj/%s.%s.obj'%(f.replace('/','_'),q));by={x['name']:x for x in o.functions()}
    for va,n in l:
        T[n][int(va,16)].append(va)
        ok,_,_,_,t=compare(o,by[n],va)
        assert ok
        for k,s,v in t:
            if '?A0x' in s: s=f+'|'+re.sub(r'\?A0x[0-9a-f]+','?A',s)
            if s.startswith(('$','.','__real','??_C')): continue
            T[s][v].append(va)
c={s:d for s,d in T.items() if len(d)>1}
print('symbols',len(T),'conflicting',len(c))
for s,d in sorted(c.items(),key=lambda x:-sum(map(len,x[1].values())))[:25]: print(s[:110],[(hex(v),len(u),u[0][-9:]) for v,u in sorted(d.items(),key=lambda x:-len(x[1]))[:4]])
json.dump({s:'0x%016X'%max(d,key=lambda v:len(d[v])) for s,d in T.items()},open(B+'sym.json','w'),indent=0,sort_keys=True)
