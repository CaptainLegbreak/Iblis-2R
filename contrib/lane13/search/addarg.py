# addarg.py LIST OUT : callee declared with fewer parameters than its dropped-argument entries need -> append zero arguments (work/VA/aa.cpp)
import sys; MM=sys.argv; sys.argv=MM[:1]; sys.path.insert(0,'/root/s/perm')
from dz import *
def one(v):
    try:
        q=R+'/queue/attempted/%s/best.cpp'%v
        if not os.path.exists(q): return v,None
        s=open(q,errors='replace').read(); V={s:'-'}; todo=[]
        for d in re.finditer(r'\b(\w+)\s*\(([^;{}]*)\)\s*(?:noexcept)?\s*;[^\n]*?//[^\n]*?0x0*([0-9A-Fa-f]{9})\b',s):
            a=d[3].upper()
            if a not in D: continue
            o=s.index('(',d.start(1)); pr=spans(s,o+1)[0]; n=len(pr) if s[o+1:d.end(2)].strip() not in('','void') else 0
            if n<4 or max(D[a])<n: continue
            need=[i for i in range(n,max(D[a])+1)]
            if any(i not in D[a] for i in need): continue
            cs=[spans(s,u.end()) for u in re.finditer(r'(?<![\w:.>])%s\s*\('%d[1],s) if not(d.start()<=u.start()<d.end())]
            if cs: todo.append((d,need,cs,a))
        if not todo: return v,None
        z=s; E=[]
        for d,need,cs,a in todo:
            E.append((d.end(2),''.join(', int nUnused%d'%i for i in need)))
            for A,e in cs: E.append((A[-1][1],', 0'*len(need)))
        for p,t in sorted(E,reverse=True): z=z[:p]+t+z[p:]
        V[z]='+'+','.join(t[3] for t in todo)
        K=list(V); r=ev(v,K); open(R+'/work/%s/aa.cpp'%v,'w').write(K[-1])
        return v,r[0],r[-1],V[K[-1]]
    except Exception as e: return v,'ERR',repr(e)[:90]
if __name__=='__main__':
    L=open(MM[1]).read().split(); O=open(MM[2],'w')
    with ProcessPoolExecutor(6) as ex:
        for r in ex.map(one,L,chunksize=4):
            if r[1] is None: continue
            print(*r,file=O,flush=True)
    print('done',file=O,flush=True)
