# plan.py VA name mod [+noinline names] [-inline names]: a source whose helpers are inlined where the image inlines them
import sys,os,pickle,re; os.environ.setdefault('FTV','2.9.1'); sys.path.insert(0,'/root/ftdl'); import slice as S
from bt import *
NM=pickle.load(open('/root/x/ft/names.%s.pkl'%S.V,'rb')); 
import manual
if S.V.startswith('tom'): manual.MAN=manual.OTHER.get(S.V,{})
NM.update(manual.MAN)
for _r in pickle.load(open('/root/x/ft/%s.res'%S.V,'rb')):
    if _r[3]>=.999 and _r[7]>4: NM.setdefault(S.base(_r[5]),int(_r[0],16))
RT={0x14157A9FC:'realloc',0x141585E48:'malloc',0x14157AA04:'free'}
BY={}
for n,a in NM.items(): BY.setdefault(a,[]).append(n)
def allmod(mod):
    p='%s/%s@all.cpp'%(S.PP,mod)
    if os.path.exists(p): return mod+'@all'
    I,D=S.tu(mod); IB,DB=S.tu(S.BM); t=re.sub(r'^[ \t]*#[^\n]*$','',open('%s/%s.cpp'%(S.PP,mod)).read(),flags=re.M); defs=[]
    if mod!=S.BM:
        for q,x in DB.items():
            if 'def' not in x or 'def' in D.get(q,{}): continue
            d=IB[x['def']]
            ids=set(S.ID.findall(S.strip(d)))
            if any(z in DB and z not in D and ('type' in DB[z] or 'enumr' in DB[z] or 'var' in DB[z]) for z in ids): continue
            d=re.sub(r'^\s*(?:(?:extern(\s*"C")?|static|inline|__forceinline)\s+)+','',d); defs.append('static '+d)
    open(p,'w').write(t+'\n}\n' if 0 else t+'\n'+'\n'.join(defs)); return mod+'@all'
def targets(va):
    b0=int(va,16); L=dis('0x'+va if not va.startswith('0x') else va); n=int(F[va_key(va)]['size']); T=[]
    for i,(a,t) in enumerate(L):
        m=re.match(r'(call|jmp) 0x([0-9a-f]+)$',t)
        if m: T.append(int(m.group(2),16)); continue
        m=re.match(r'jmp \+(-?[0-9a-f]+)$',t)
        if m and not 0<=int(m.group(1),16)<n: T.append(b0+int(m.group(1),16))
    return T
RP={'realloc':'void* %s(void*, size_t);','malloc':'void* %s(size_t);','free':'void %s(void*);'}
def fix(t):
    if 'sub_0000000141571240' in t:
        t=re.sub(r'(// memset\n)?[^\n]*sub_0000000141571240\([^\n]*\);\s+// 0x0*141571240\n','extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);\n',t,count=1) if 'extern "C" void* memset(' not in t else re.sub(r'(// memset\n)?[^\n]*sub_0000000141571240\([^\n]*\);\s+// 0x0*141571240\n','',t,count=1)
        t=t.replace('sub_0000000141571240','memset')
    if not S.V.startswith('tom'): return t
    for a,n in RT.items():
        sy='sub_%016X'%a
        if re.search(r'#define X\w+ +%s\b'%n,t):
            t=re.sub(r'(#define X\w+ +)%s\b'%n,lambda m:m.group(1)+sy,t)
            if sy+'(' not in re.sub(r'#define.*','',t):
                i=t.index('\n#define '); j=t.index('\n\n',i); t=t[:j+2]+RP[n]%sy+'   // 0x%016X'%a+'\n\n'+t[j+2:]
    for q,v in (('KARATSUBA_MUL_CUTOFF',80),('KARATSUBA_SQR_CUTOFF',120),('TOOM_MUL_CUTOFF',350),('TOOM_SQR_CUTOFF',400)):
        if q in t: t=re.sub(r'extern [^;]*\b%s;.*\n'%q,'',t); i=t.index('\n\n',t.index('\n#define ')); t=t[:i]+'\n\nstatic const int %s = %d;'%(q,v)+t[i:]
    return t
def build(va,name,mod,no=(),yes=(),**k):
    am=allmod(mod); I,D=S.tu(am); T=targets(va); f={}; unk=[]
    for a in T:
        q=[z for z in BY.get(a,[]) if z in D]
        if q: f[q[0]]=a
        elif a not in(0x14156E94C,0x14156DEB0,0x1415AAA30,0x14156F4E8) : unk.append(a)
    for q in no:
        n,a=q.split('=') if '=' in q else (q,None); f[n]=int(a,16) if a else NM.get(n)
    for q in yes: f.pop(q,None)
    if name in f and name not in no: pass
    def tg(a):
        o=[]
        try: ts=targets('%X'%a)
        except Exception: return o
        for x in ts:
            q=[z for z in BY.get(x,[]) if z in D]
            if q: o.append((q[0],x))
        return o
    S.PLAN={'targets':tg,'depth':k.pop('depth',9),'tables':k.pop('tables',False),'funcs':f,'data':{q:a for q,a in NM.items() if 'var' in D.get(q,{})}}
    try: t,bad=S.gen(va,name,am,**k)
    finally: S.PLAN=None
    t=fix(t)
    return t,bad,unk,f
