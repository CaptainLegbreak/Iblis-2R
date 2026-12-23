# bitsw.py LIST OUT : quest flag helpers written through a BITMANIP helper that takes the buffer pointer and a 64-bit bit number
import sys,re,os
ARGS=sys.argv; sys.argv=ARGS[:1]; sys.path.insert(0,'/root/s/perm')
from evalf import *
from concurrent.futures import ProcessPoolExecutor
P=re.compile(r'(?:__forceinline|inline) (\w+) (\w+)\((\w+)\s*\*\s*(\w+)\s*,\s*int (\w+)\s*,\s*int (\w+)\)\s*\{((?:[^{}]|\{[^{}]*\})*?)\}',re.S)
def forms(m):
    ty,nm,T,f,q,st,body=m.groups()
    if '3' not in body or ('>>' not in body and '/' not in body): return []
    a='D2_ASSERT(%s); '%f if 'D2_ASSERT' in body else ''
    buf=re.search(r'%s->(\w+)'%f,body); 
    if not buf: return []
    b=buf[1]; set_=re.search(r'\|=',body); clr=re.search(r'&=',body)
    tm=re.search(r'(\w+)\[[^\]]*&\s*7\]',body); mask=tm[1]+'[%s]' if tm else '(1 << (%s))'
    o=[]
    for bt,idx in(('long long','n & 7'),('long long','(int)n & 7'),('int','n & 7')):
        for base,arg in(('int nBase = 16 * %s; '%q,'(long long)nBase + %s'%st),('','16 * %s + %s'%(q,st)),('unsigned nBase = 16 * %s; '%q,'(long long)nBase + %s'%st),('','%s + 16 * %s'%(st,q))):
            if set_ or clr: e='p[n >> 3] %s %s;'%('|=' if set_ else '&=',(mask if set_ else ('~'+mask if not tm else mask))%idx); h='__forceinline void Bit_%s(unsigned char* p, %s n) { %s }\n'%(nm,bt,e); g='__forceinline %s %s(%s* %s, int %s, int %s) { %s%sBit_%s(%s->%s, %s); }'%(ty,nm,T,f,q,st,a,base,nm,f,b,arg)
            else: h='__forceinline int Bit_%s(unsigned char* p, %s n) { return p[n >> 3] & %s; }\n'%(nm,bt,mask%idx); g='__forceinline %s %s(%s* %s, int %s, int %s) { %s%sreturn Bit_%s(%s->%s, %s) != 0; }'%(ty,nm,T,f,q,st,a,base,nm,f,b,arg)
            o.append(h+g)
    return o
def one(v):
    try:
        s=open(R+'/queue/attempted/%s/best.cpp'%v,errors='replace').read()
        M=[(m,forms(m)) for m in P.finditer(s)]; M=[x for x in M if x[1]]
        if not M: return v,None
        V=[('-',s)]
        for k in range(12):
            z=s
            for m,f in reversed(M): z=z[:m.start()]+f[k]+z[m.end():]
            V.append(('all%d'%k,z))
            if len(M)>1:
                for j,(m,f) in enumerate(M): V.append(('%d_%d'%(j,k),s[:m.start()]+f[k]+s[m.end():]))
        r=ev(v,[x[1] for x in V]); k=min(range(len(r)),key=lambda q:r[q])
        if r[k]<r[0]: os.makedirs(R+'/work/'+v,exist_ok=True); open(R+'/work/%s/bit.cpp'%v,'w').write(V[k][1])
        return v,r[0],r[k],V[k][0],len(V)
    except Exception as e: return v,'ERR',repr(e)[:80]
if __name__=='__main__':
    L=open(ARGS[1]).read().split(); O=open(ARGS[2],'w')
    with ProcessPoolExecutor(4) as ex:
        for r in ex.map(one,L):
            if r[1] is None: continue
            print(*r,file=O,flush=True)
    print('done',file=O,flush=True)
