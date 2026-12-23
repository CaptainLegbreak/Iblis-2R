# minna.py VA:file ... : drops every noalias that isn't needed, labels the rest, writes work/VA/ok.cpp
import sys,re
ARGS=sys.argv; sys.argv=ARGS[:1]; sys.path.insert(0,'/root/s/perm')
from evalf import *
NOTE='// noalias (non-original): the link had the bodies of the callees marked so and knew what they leave alone.\n'
for a in ARGS[1:]:
    v,f=a.split(':'); t=open(f'{R}/work/{v}/{f}.cpp').read(); K='__declspec(noalias) '
    if ev(v,[t])[0]>0.06: print(v,'not equal'); continue
    k=0
    while True:
        ps=[m.start() for m in re.finditer(re.escape(K),t)]
        V=[t[:p]+t[p+len(K):] for p in ps]; r=ev(v,V) if V else []
        g=[i for i,x in enumerate(r) if x<=0.06]
        if not g: break
        # drop all droppable at once if that works, else the first
        w=t
        for i in reversed(g): w=w[:ps[i]]+w[ps[i]+len(K):]
        t=w if len(g)>1 and ev(v,[w])[0]<=0.06 else V[g[0]]
    n=t.count(K)
    if n and 'noalias (non-original)' not in t:
        i=t.rindex('\n',0,t.index(K))+1; t=t[:i]+NOTE+t[i:]
    open(f'{R}/work/{v}/ok.cpp','w').write(t); print(v,'noalias left',n,[re.search(r'(\w+)\(',t[m.end():])[1] for m in re.finditer(re.escape(K),t)],flush=True)
