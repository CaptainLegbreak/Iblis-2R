# ipmin.py VA... : which solved callee bodies are needed for the ip.cpp score
import sys; ME=sys.argv; sys.argv=ME[:1]; sys.path.insert(0,'/root/s/perm')
from ipra import *
for v in ME[1:]:
    best=None
    for q in [R+'/work/%s/%s.cpp'%(v,x) for x in('ck','lv','ex','tg','bit','gd')]+[R+'/queue/attempted/%s/best.cpp'%v]:
        if os.path.exists(q):
            s=open(q,errors='replace').read(); sc=ev(v,[s])[0]
            if best is None or sc<best[0]: best=(sc,s)
    b0,s=best
    L=[(n,a.upper()) for n,a in re.findall(r'\b(\w+)\s*\([^;{}\n]*\)\s*(?:noexcept)?\s*;[^\n]*?//[^\n]*?0x0*([0-9A-Fa-f]{9})\b',s) if a.upper()!=v]
    L=[x for x in dict.fromkeys(L) if cand(x[1])][:12]; L=[x for x in L if variant(s,[x])]
    cur=L; sc=ev(v,[variant(s,L)])[0]
    while len(cur)>1:
        T=[cur[:i]+cur[i+1:] for i in range(len(cur))]; r=ev(v,[variant(s,t) for t in T]); k=min(range(len(r)),key=lambda i:r[i])
        if r[k]<=sc+0.01: cur=T[k]; sc=r[k]
        else: break
    open(R+'/work/%s/ipm.cpp'%v,'w').write(variant(s,cur)); print(v,b0,sc,cur,flush=True)
