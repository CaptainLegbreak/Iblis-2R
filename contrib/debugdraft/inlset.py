"""inlset.py: debug functions that the release can't hold as a function of its own: a paired caller's twin has no unknown callee left -> inl.json"""
import json,collections
import pair2,run
from pair2 import B
P={int(r,16)-B:int(d,16)-B for r,d in run.load().items()}
sure=set(P)
for f in('p3.json','p2.json'):
    for r,(d,x,e) in json.load(open(f)).items(): P.setdefault(int(r,16)-B,int(d,16)-B)
S=pair2.Pairer(P); Dm=set(P.values())
U={}; K={int(x,16)-B for x in('14074FB60','14074FF70','1414E7F88','1414DFC2C','1414DFC8C')}
for r in P: U[r]={c for c in S.C2.get(r,()) if c not in P and c not in K}
H=collections.defaultdict(list)   # debug callee -> [unknown sets]
for r,d in P.items():
    for v in S.C1.get(d,()):
        if v not in Dm: H[v].append((r,U[r]))
F={}
for v,l in H.items():
    # share of callers that leave no room
    z=sum(not u for _,u in l); 
    if z: F[v]=(z,len(l)); continue
    c=collections.Counter(t for _,u in l for t in u)
    if len(l)>=2 and c.most_common(1)[0][1]==1: F[v]=(0,len(l))
print(len(H),len(F),sum(1 for z,n in F.values() if z>=max(1,.3*n)))
json.dump({'%09X'%(v+B):[z,n] for v,(z,n) in F.items()},open('inl.json','w'))
