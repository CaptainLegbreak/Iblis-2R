# subna.py K N FILE(VA src per line): subsets of noalias over the callees (all if few, else 96 random), writes work/VA/ns.cpp, /root/s/ns2.txt
import sys,re,random,itertools
ARGS=sys.argv; sys.argv=ARGS[:1]; sys.path.insert(0,'/root/s/perm')
from evalf import *
K,NN=int(ARGS[1]),int(ARGS[2]); M=int(ARGS[4]) if len(ARGS)>4 else 128
D=re.compile(r'^(\s*)(extern "C" |static )?(__declspec\(noalias\) )?((?!extern|class|struct|virtual|using|typedef|inline|template|#|//|friend|return|__declspec|__forceinline)[A-Za-z_][^;={}]*\([^;{}]*\)( const)?;[ \t]*//.*0x0*14[0-9A-Fa-f]{7})',re.M)
for n,l in enumerate(open(ARGS[3])):
    if n%NN!=K: continue
    v,f=l.split()[:2]; os.makedirs(f'{R}/work/{v}',exist_ok=True)
    try:
        t=open(f if '/' in f else f'{R}/work/{v}/{f}.cpp',errors='replace').read(); ms=list(D.finditer(t)); c=len(ms)
        if not c: continue
        def mk(bits):
            o='';p=0
            for m,b in zip(ms,bits): o+=t[p:m.start()]+m[1]+(m[2] or '')+('__declspec(noalias) ' if b else '')+m[4]; p=m.end()
            return o+t[p:]
        if 2**c<=M: S=list(itertools.product((0,1),repeat=c))
        else:
            random.seed(1); S=[(0,)*c,(1,)*c]+[tuple(int(i==j) for i in range(c)) for j in range(c)]+[tuple(int(i!=j) for i in range(c)) for j in range(c)]
            S=S[:M]
            while len(S)<M: 
                q=random.choice((.3,.5,.7)); S.append(tuple(int(random.random()<q) for _ in range(c)))
        r=ev(v,[mk(b) for b in S]); i=min(range(len(r)),key=lambda i:(r[i],sum(S[i])))
        open(f'{R}/work/{v}/ns.cpp','w').write(mk(S[i])); x=str(final(v,mk(S[i])))[:200] if r[i]<=.06 else ''
        print(v,c,r[0],round(r[i],2),S[i],x,file=open('/root/s/ns2.txt','a'),flush=True)
    except Exception as e: print(v,'ERR',str(e)[:100],file=open('/root/s/ns2.txt','a'),flush=True)
