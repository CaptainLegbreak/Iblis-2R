# exsw.py LIST OUT : the quest's own data through a pointer to the embedded part (T1), and the seed getter's assert after the early return (T2)
import sys,re,os
ARGS=sys.argv; sys.argv=ARGS[:1]; sys.path.insert(0,'/root/s/perm')
from evalf import *
from concurrent.futures import ProcessPoolExecutor
KS=((0x20,0x260),(0x20,0x2F0),(0x20,0x10000))
SZ={'char':1,'bool':1,'uint8_t':1,'int8_t':1,'unsigned char':1,'signed char':1,'short':2,'unsigned short':2,'uint16_t':2,'int16_t':2,'wchar_t':2,'int':4,'unsigned':4,'unsigned int':4,'uint32_t':4,'int32_t':4,'float':4,'long':4,'unsigned long':4,'long long':8,'unsigned long long':8,'uint64_t':8,'int64_t':8,'__int64':8,'unsigned __int64':8,'double':8}
def num(x):
    x=re.sub(r'\s','',x)
    try: return eval(x,{}) if re.match(r'^[0-9a-fA-Fx+\-*()]+$',x) else None
    except Exception: return None
def layout(body):
    body=re.sub(r'//[^\n]*','',body); body=re.sub(r'/\*.*?\*/','',body,flags=re.S); o=0; F={}
    for m in body.split(';'):
        m=m.strip()
        if not m: continue
        if '(' in m or '{' in m: return F
        q=re.match(r'^((?:const |struct |unsigned |signed |long )*\w+)\s*(.*)$',m,re.S)
        if not q: return F
        t,rest=q[1],q[2]
        if re.match(r'^(unsigned|signed|long)$',t.split()[-1]) is None: pass
        for k,d in enumerate(rest.split(',')):
            d=d.strip(); p=d.startswith('*'); r=re.match(r'^[*&\s]*(?:const )?(\w+)\s*((?:\[[^\]]*\])*)$',d)
            if not r:
                return F
            s=8 if p else SZ.get(t.replace('const ','').replace('struct ',''))
            if s is None: return F
            n=1
            for a in re.findall(r'\[([^\]]*)\]',r[2]):
                x=num(a)
                if x is None: return F
                n*=x
            o=(o+s-1)//s*s; F[r[1]]=o; o+=s*n
    return F
def structs(s):
    D={}
    for m in re.finditer(r'struct (\w+)\s*(?::[^{;]*)?\{',s):
        i=m.end(); d=1; j=i
        while d and j<len(s): d+=(s[j]=='{')-(s[j]=='}'); j+=1
        D[m[1]]=layout(s[i:j-1])
    return D
def target(v,s):
    m=list(re.finditer(r'// 0x0*%s\s*\n'%v,s))
    if not m: return None
    i=m[-1].end(); b=s.find('{',i); d=1; j=b+1
    while d and j<len(s): d+=(s[j]=='{')-(s[j]=='}'); j+=1
    return i,b,j
def variants(v,s):
    V=[]
    t=target(v,s)
    if t:
        i,b,j=t; D=structs(s); head=s[i:b]; body=s[b+1:j]
        for m in re.finditer(r'(?:const )?(\w+)\s*\*\s*(?:const )?(\w+)',head):
            T,p=m[1],m[2]; F=D.get(T) or {}
            used={f for f in re.findall(r'\b%s->(\w+)'%p,body) if f in F}
            for K,hi in KS:
                ex={f for f in used if K<=F[f]<hi}
                if not ex: continue
                nb=re.sub(r'\b%s->(%s)\b'%(p,'|'.join(sorted(ex,key=len,reverse=True))),r'((%s*)((char*)pExx - %d))->\1'%(T,K),body)
                V.append(('ex%X_%s'%(K,p),s[:b+1]+'\n    char* pExx = (char*)%s + %d;\n'%(p,K)+nb+s[j:]))
        # locals of a struct pointer type, right after their definition
        for m in re.finditer(r'\n\s*(?:const )?(\w+)\s*\*\s*(\w+)\s*=[^;{}]*;',body):
            T,p=m[1],m[2]; F=D.get(T) or {}
            used={f for f in re.findall(r'\b%s->(\w+)'%p,body[m.end():]) if f in F and 0x24<=F[f]<0x2B0}
            if 'uest' in T and used:
                nb=re.sub(r'\b%s->(%s)\b'%(p,'|'.join(sorted(used,key=len,reverse=True))),r'((%s*)((char*)pExx - 36))->\1'%T,body[m.end():])
                V.append(('loc_%s'%p,s[:b+1]+body[:m.end()]+'\n    char* pExx = (char*)%s + 36;\n'%p+nb+s[j:]))
    def g(x):
        return x
    r=[]
    for m in re.finditer(r'(inline [^;{}]*?\{\s*)((?:[^{};]*;\s*)?)D2_ASSERT\(([^;]*)\);\s*return ([^;{}]*);\s*\}',s):
        r.append((m.start(),m.end(),m[1]+m[2]+'if (%s) return %s; D2_ASSERT(%s); return 0; }'%(m[3],m[4],m[3]),m[0]))
    r=[x for x in r if '&' not in re.match(r'inline ([^(]*)\(',x[3])[1]]
    def app(z,sel):
        for a,e,n,_ in sorted(sel,reverse=True): z=z[:a]+n+z[e:]
        return z
    if r:
        V.append(('as_all',app(s,r)))
        if len(r)>1:
            for k,x in enumerate(r): V.append(('as%d'%k,app(s,[x])))
    if r and t:   # both
        for n,z in list(V):
            if n.startswith('ex') or n.startswith('loc'):
                rr=[(z.index(x[3]),z.index(x[3])+len(x[3]),x[2],x[3]) for x in r if x[3] in z]
                V.append((n+'+as',app(z,rr)))
    return V
def one(v):
    try:
        s=open(R+'/queue/attempted/%s/best.cpp'%v,errors='replace').read(); V=variants(v,s)
        if not V: return v,None
        r=ev(v,[s]+[x[1] for x in V]); k=min(range(len(r)),key=lambda q:r[q])
        if r[k]<r[0]: os.makedirs(R+'/work/'+v,exist_ok=True); open(R+'/work/%s/ex.cpp'%v,'w').write(([s]+[x[1] for x in V])[k])
        return v,r[0],r[k],(['-']+[x[0] for x in V])[k],len(V)
    except Exception as e: return v,'ERR',repr(e)[:80]
if __name__=='__main__':
    L=open(ARGS[1]).read().split(); O=open(ARGS[2],'w')
    with ProcessPoolExecutor(4) as ex:
        for r in ex.map(one,L):
            if r[1] is None: continue
            print(*r,file=O,flush=True)
    print('done',file=O,flush=True)
