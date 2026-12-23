# ipra.py LIST OUT : put the solved bodies of callees into the unit (noinline), so the compiler knows which registers they keep -> work/VA/ip.cpp (scoring only)
import sys,re,os,json
MY=sys.argv; sys.argv=MY[:1]; sys.path.insert(0,'/root/s/perm')
from evalf import *
from concurrent.futures import ProcessPoolExecutor
F=None
def cand(a):
    for d in('matched','submitted'):
        p=R+'/queue/%s/%s/candidate.cpp'%(d,a)
        if os.path.exists(p): return p
def body(a,k):
    p=cand(a)
    if not p or os.path.getsize(p)>9000: return None
    s=open(p,errors='replace').read()
    inc=re.findall(r'^\s*#\s*include[^\n]*',s,re.M); s=re.sub(r'^\s*#\s*(?:include|pragma)[^\n]*','',s,flags=re.M)
    m=[x for x in re.finditer(r'//\s*0x0*([0-9A-Fa-f]{9,})\b[^\n]*\n((?:\s*//[^\n]*\n)*)\s*([^\n;{}]*?\b(\w+)\s*\([^;{}]*\)\s*(?:noexcept)?\s*\{)',s) if x[1].upper()==a]
    if not m: return None
    m=m[-1]
    if '::' in m[3].split('(')[0] or '~' in m[3]: return None
    s=s[:m.start(3)]+'__declspec(noinline) '+s[m.start(3):]
    s=re.sub(r'//\s*0x[^\n]*','',s)
    return inc,'namespace ip%d {\n%s\n}\n'%(k,s),m[4]
def variant(s,L):
    # L: list of (name, addr)
    out=s; pre=''; incs=[]; n=0
    for k,(nm,a) in enumerate(L):
        b=body(a,k)
        if not b: continue
        d=re.search(r'\b%s\s*\([^;{}]*\)\s*(?:noexcept)?\s*;[^\n]*\n'%re.escape(nm),out)
        if not d: continue
        t=out[d.end():]; t2=re.sub(r'(?<![\w:.>])%s\s*\('%re.escape(nm),'((decltype(&::%s))&ip%d::%s)('%(nm,k,b[2]),t)
        if t2==t: continue
        out=out[:d.end()]+t2; pre+=b[1]; incs+=b[0]; n+=1
    if not n: return None
    i=[m.end() for m in re.finditer(r'^\s*#\s*(?:include|pragma)[^\n]*\n',out,re.M)]; i=max(i) if i else 0
    return '\n'.join(dict.fromkeys(incs))+'\n'+out[:i]+pre+out[i:]
def one(v):
    try:
        best=None
        for q in [R+'/work/%s/%s.cpp'%(v,x) for x in('ck','lv','ex','tg','bit','gd')]+[R+'/queue/attempted/%s/best.cpp'%v]:
            if os.path.exists(q):
                s=open(q,errors='replace').read(); sc=ev(v,[s])[0]
                if best is None or sc<best[0]: best=(sc,s)
        b0,s=best
        if b0>=9999: return v,None
        L=[(n,a.upper()) for n,a in re.findall(r'\b(\w+)\s*\([^;{}\n]*\)\s*(?:noexcept)?\s*;[^\n]*?//[^\n]*?0x0*([0-9A-Fa-f]{9})\b',s) if a.upper()!=v]
        L=[(n,a) for n,a in dict.fromkeys(L) if cand(a)][:12]
        V={}
        for l in ([L] if len(L)>1 else [])+[[x] for x in L]:
            t=variant(s,l)
            if t: V[t]='+'.join(a for n,a in l) if len(l)<len(L) or len(L)==1 else 'all'
        if not V: return v,None
        K=list(V); r=ev(v,K); k=min(range(len(r)),key=lambda q:r[q])
        if r[k]<b0-0.01: os.makedirs(R+'/work/'+v,exist_ok=True); open(R+'/work/%s/ip.cpp'%v,'w').write(K[k])
        return v,b0,r[k],V[K[k]],len(K)
    except Exception as e: return v,'ERR',repr(e)[:80]
if __name__=='__main__':
    L=open(MY[1]).read().split(); O=open(MY[2],'w')
    with ProcessPoolExecutor(4) as ex:
        for r in ex.map(one,L):
            if r[1] is None: continue
            print(*r,file=O,flush=True)
    print('done',file=O,flush=True)
