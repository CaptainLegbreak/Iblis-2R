# tagd.py LIST OUT : a dropped int/pointer argument passed as an empty tag object (constexpr global by value; Tag(); local) -> work/VA/td.cpp
import sys; MM=sys.argv; sys.argv=MM[:1]; sys.path.insert(0,'/root/s/perm')
from dz import *
def one(v):
    try:
        s=None; V={}
        q=R+'/queue/attempted/%s/best.cpp'%v
        for n,p in(('best',q),('dz',R+'/work/%s/dz.cpp'%v),('dzp',R+'/work/%s/dzp.cpp'%v)):
            if not os.path.exists(p): continue
            s=open(p,errors='replace').read(); V.setdefault(s,n+':-'); X=[]
            for d in re.finditer(r'\b(\w+)\s*\([^;{}]*\)\s*(?:noexcept)?\s*;[^\n]*?//[^\n]*?0x0*([0-9A-Fa-f]{9})\b',s):
                a=d[2].upper()
                if a not in D: continue
                pr=spans(s,s.index('(',d.start(1))+1)[0]
                cs=[spans(s,u.end())[0] for u in re.finditer(r'(?<![\w:.>])%s\s*\('%d[1],s) if not(d.start()<=u.start()<d.end())]
                for i in D[a]:
                    if i<len(pr) and cs and all(i<len(A) for A in cs): X.append((pr[i],[A[i] for A in cs],s[pr[i][0]:pr[i][1]]))
            if not X: continue
            ls=s.rfind('\n',0,min(x[0][0] for x in X))+1
            for pi,x in list(enumerate(X))+([('all',None)] if len(X)>1 else []):
                Y=X if x is None else [x]
                for m,(dcl,arg) in {'g':('struct TagD_ { explicit TagD_() = default; };\ninline constexpr TagD_ g_tTagD{};\n','g_tTagD'),'t':('struct TagD_ {};\n','TagD_()'),'b':('struct TagD_ {};\n','{}')}.items():
                    E=[(ls,ls,dcl)]
                    for p,C_,_ in Y:
                        E.append((p[0],p[1],' TagD_')); E+=[(c[0],c[1],' '+arg) for c in C_]
                    z=s
                    for a,b,r in sorted(E,reverse=True): z=z[:a]+r+z[b:]
                    if 'std:c++' not in z: z='// iblis: std:c++17\n'+z
                    V.setdefault(z,'%s:%s%s'%(n,m,pi))
        if len(V)<2 or s is None: return v,None
        K=list(V); r=ev(v,K); k=min(range(len(r)),key=lambda q:r[q]); b=min(r[i] for i,x in enumerate(K) if V[x].endswith(':-'))
        if r[k]<b: open(R+'/work/%s/td.cpp'%v,'w').write(K[k])
        return v,b,r[k],V[K[k]],len(K)
    except Exception as e: return v,'ERR',repr(e)[:80]
if __name__=='__main__':
    L=open(MM[1]).read().split(); O=open(MM[2],'w')
    with ProcessPoolExecutor(4) as ex:
        for r in ex.map(one,L):
            if r[1] is None: continue
            print(*r,file=O,flush=True)
    print('done',file=O,flush=True)
