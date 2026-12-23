# climbna.py K N : leads of allnoalias.py (work/VA/na.cpp): toggles noalias one callee at a time while it helps, writes work/VA/nb.cpp
import sys,os,re,glob
ARGS=sys.argv; sys.argv=ARGS[:1]; sys.path.insert(0,'/root/s/perm')
from evalf import *
K,NN=int(ARGS[1]),int(ARGS[2]); mx=float(ARGS[3]) if len(ARGS)>3 else 25
D=re.compile(r'^(\s*)(extern "C" |static )?(__declspec\(noalias\) )?((?!extern|class|struct|virtual|using|typedef|inline|template|#|//|friend|return|__declspec|__forceinline)[A-Za-z_][^;={}]*\([^;{}]*\)( const)?;[ \t]*//.*0x0*14[0-9A-Fa-f]{7})',re.M)
q=[l.split() for f in glob.glob('/root/s/na?.txt') for l in open(f) if ' *' in l]
q=sorted([(float(x[2]),x[0]) for x in q if float(x[2])<mx])
for n,(s0,v) in enumerate(q):
    if n%NN!=K: continue
    try:
        t=open(f'{R}/work/{v}/na.cpp').read(); best=s0
        for _ in range(6):
            ms=list(D.finditer(t))
            if not ms: break
            V=[t]+[t[:m.start()]+m[1]+(m[2] or '')+('' if m[3] else '__declspec(noalias) ')+m[4]+t[m.end():] for m in ms[:60]]
            r=ev(v,V); i=min(range(len(r)),key=lambda i:r[i])
            if r[i]>=r[0]-0.01: break
            t=V[i]; best=r[i]
            if best<=0.05: break
        open(f'{R}/work/{v}/nb.cpp','w').write(t); x=''
        if best<=0.05: x=str(final(v,t))[:250]
        print(v,s0,round(best,2),x,file=open('/root/s/nb.txt','a'),flush=True)
    except Exception as e: print(v,'ERR',e,file=open('/root/s/nb.txt','a'),flush=True)
