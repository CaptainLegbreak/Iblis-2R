# lev.py LIST OUT [bases] : quest levers combined: flag set reads the buffer first, get through BITMANIP, id starts at -1, unsigned id
import sys,re,os,itertools
ARGS=sys.argv; sys.argv=ARGS[:1]; sys.path.insert(0,'/root/s/perm')
from evalf import *
from bitsw import P
from concurrent.futures import ProcessPoolExecutor
ID=re.compile(r'inline (?:unsigned int|unsigned|uint32_t|int) (\w+)\(((?:const )?\w+\s*\*\s*(\w+)[^)]*)\)\s*\{\s*(?:return (?:\3|\3 != nullptr) \? \3->(\w+) : -1;|if \(!\3\)\s*(?:\{\s*)?return -1;\s*(?:\}\s*)?return \3->(\w+);|return \3\?\3->(\w+):-1;)\s*\}',re.S)
TE=re.compile(r'(\w+(?:->\w+)*) \? \1->(\w+) : -1\b')
def hs(m,g,k):
    ty,nm,T,f,q,st,body=m.groups()
    if '3' not in body or ('>>' not in body and '/' not in body): return None
    a='D2_ASSERT(%s); '%f if 'D2_ASSERT' in body else ''
    x=re.search(r'%s->(\w+)'%f,body)
    if not x: return None
    x=x[1]; s_=re.search(r'\|=',body); c_=re.search(r'&=',body); tm=re.search(r'(\w+)\[[^\]]*&\s*7\]',body)
    mk=tm[1]+'[n & 7]' if tm else '(1 << (n & 7))'
    if s_ or c_:
        if k==0: return None
        e='p[n >> 3] %s %s;'%('|=' if s_ else '&=',mk if s_ else '~'+mk)
        call=('unsigned char* pBits = %s->%s; int nBase = 16 * %s; Bit_%s(pBits, (long long)nBase + %s);'%(f,x,q,nm,st),'Bit_%s(%s->%s, 16 * %s + %s);'%(nm,f,x,q,st))[k-1]
        return '__forceinline void Bit_%s(unsigned char* p, long long n) { %s }\n__forceinline %s %s(%s* %s, int %s, int %s) { %s%s }'%(nm,e,ty,nm,T,f,q,st,a,call)
    if g==0: return None
    call=('int nBase = 16 * %s; return Bit_%s(%s->%s, (long long)nBase + %s) != 0;'%(q,nm,f,x,st),'return Bit_%s(%s->%s, 16 * %s + %s) != 0;'%(nm,f,x,q,st),'unsigned char* pBits = %s->%s; int nBase = 16 * %s; return Bit_%s(pBits, (long long)nBase + %s) != 0;'%(f,x,q,nm,st))[g-1]
    return '__forceinline int Bit_%s(unsigned char* p, long long n) { return p[n >> 3] & %s; }\n__forceinline %s %s(%s* %s, int %s, int %s) { %s%s }'%(nm,mk,ty,nm,T,f,q,st,a,call)
def ids(s,k):
    if k==0: return s
    t='int' if k==1 else 'unsigned int'
    z=ID.sub(lambda m:'inline %s %s(%s) { %s nId = -1; if (%s) nId = %s->%s; return nId; }'%(t,m[1],m[2],t,m[3],m[3],m[4] or m[5] or m[6]),s)
    if TE.search(z):
        i=z.rfind('// 0x',0,TE.search(z).start())
        us={m[2] for m in TE.finditer(z)}
        for f in us: z=re.sub(r'(\w+(?:->\w+)*) \? \1->%s : -1\b'%f,r'IdOf_%s(\1)'%f,z)
        h=''.join('template <class T> inline %s IdOf_%s(T* p) { %s nId = -1; if (p) nId = p->%s; return nId; }\n'%(t,f,t,f) for f in us)
        z=z[:i]+h+z[i:] if i>0 else None
    if k==2 and z: z=re.sub(r'(?<!unsigned )\bint (\w+) = -1;(\s*if \([^\n]*\)\s*\1 = [^;\n]*->\w+;)',r'unsigned int \1 = -1;\2',z)
    return z
def V_(s):
    o={}
    for g in range(4):
        for k in range(3):
            z=s
            for m in reversed(list(P.finditer(s))):
                h=hs(m,g,k)
                if h: z=z[:m.start()]+h+z[m.end():]
            for i in range(3):
                y=ids(z,i)
                if y and y not in o: o[y]='g%dk%di%d'%(g,k,i)
    return o
def one(v):
    try:
        B=[]
        for q,n in [(R+'/queue/attempted/%s/best.cpp'%v,'best')]+[(R+'/work/%s/%s.cpp'%(v,x),x) for x in('ex','tg','gd','bit')]:
            if os.path.exists(q): B.append((n,open(q,errors='replace').read()))
        V={}
        for n,s in B:
            for y,x in V_(s).items(): V.setdefault(y,n+':'+x)
        if len(V)<=len(B): return v,None
        K=list(V); r=ev(v,K); k=min(range(len(r)),key=lambda q:r[q]); b=min(r[i] for i,x in enumerate(K) if V[x].endswith('g0k0i0'))
        if r[k]<b: os.makedirs(R+'/work/'+v,exist_ok=True); open(R+'/work/%s/lv.cpp'%v,'w').write(K[k])
        return v,b,r[k],V[K[k]],len(V)
    except Exception as e: return v,'ERR',repr(e)[:80]
if __name__=='__main__':
    L=open(ARGS[1]).read().split(); O=open(ARGS[2],'w')
    with ProcessPoolExecutor(4) as ex:
        for r in ex.map(one,L):
            if r[1] is None: continue
            print(*r,file=O,flush=True)
    print('done',file=O,flush=True)
