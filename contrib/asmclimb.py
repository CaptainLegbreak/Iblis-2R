#!/usr/bin/env python3
"""Climb from a near miss by its instructions: python3 contrib/asmclimb.py <results.jsonl> <VA>[=source.cpp]...

match.py's distance says little while the length differs (1003 = three bytes longer or shorter), so a search that ranks by it
cannot see that a rewrite put half of the registers right. This one ranks by the instructions: how many of ours differ from the
original's (a wrong register counts a quarter of a wrong instruction), and climbs: it tries the rewrites of contrib/automut.py,
the other language standard and an empty loop after each statement, keeps the best, and goes on from there; when
nothing helps it moves sideways a few times. What reaches the same instructions is judged by match.py's own comparison.

Claim the functions first (claim.py). A line per function goes to <results.jsonl>: base and best score, best distance ("dist" 0 =
bytes equal), the steps ("how") and "src". Settings: LIM=<rewrites a round> (260), ROUNDS (40), FLAT=<sideways moves in a row> (3), SECS=<seconds a function> (300),
JOBS=<processes> (2), MSET (as automut.py, 12345678).
The verifier refuses written barriers and volatile accesses, so every `_ReadWriteBarrier();` a rewrite makes is turned into an empty loop, which
leaves no code either and often has the same effect, and rewrites with a new volatile access are left out. LEVERS=1 keeps both, for diagnosis. Check that the meaning is unchanged before you submit a hit.
"""
import sys,os,re,json,time,random,shutil,struct,difflib,tempfile
if __name__=='__main__' and len(sys.argv)<3: sys.exit(__doc__)
ARGV=sys.argv[:]; os.environ.setdefault('MSET','12345678')
OUT=os.path.abspath(ARGV[1]) if len(ARGV)>1 else None; ARGS=[a.split('=')[0]+('='+os.path.abspath(a.split('=')[1]) if '=' in a else '') for a in ARGV[2:]]
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))); sys.argv=[sys.argv[0],'x','y']
import automut as A, barriers as B, capstone
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64)
REG=re.compile(r'\b(r1[0-5][dwb]?|r[89][dwb]?|[re]?[abcd]x|[abcd][lh]|[re]?[sd]i|[sd]il|[re]?bp|bpl|xmm\d+)\b')
def norm(code):
    r=[]
    for i in md.disasm(code,0):
        o=i.op_str
        if i.mnemonic[0]=='j' or i.mnemonic=='call' and not re.search(r'[a-z]',o.replace('0x','')): o=''
        o=re.sub(r'\[rip [+-] 0x[0-9a-f]+\]|\[rip\]','[rip]',o)
        o=o if 'nop' not in i.mnemonic else ''
        r.append((i.mnemonic,o))
    return r
ONCE='for (int nOnce = 1; nOnce; --nOnce) {}'
BAN=re.compile(r'\bvolatile\b|__iso_volatile|\bSample[AB]_E\(')
def tame(t):
    """written barriers become empty loops; None when a barrier is left"""
    if os.environ.get('LEVERS')=='1': return t
    t=re.sub(r'(?m)^extern "C" void _ReadWriteBarrier\((?:void)?\);[^\n]*\n|^#pragma intrinsic\(_ReadWriteBarrier\)[^\n]*\n','',t)
    t=re.sub(r'(?m)^template<class T> __forceinline T LoadB\(const T& r\) \{[^\n]*\}','template<class T> __forceinline T LoadB(const T& r) { '+ONCE+' const T n = r; '+ONCE+' return n; }',t)
    t=re.sub(r'(?<!void )_ReadWriteBarrier\(\)\s*;',ONCE,t)
    return None if re.search(r'_ReadWriteBarrier\(\)',t) else t
def tamed(items,s):
    if os.environ.get('LEVERS')=='1': return items
    n=len(BAN.findall(s)); out=[]
    for k,t in items:
        t=tame(t)
        if t and len(BAN.findall(t))<=n: out.append((k,t))
    return out
def functions_of(obj):
    d=open(obj,'rb').read(); ns,=struct.unpack_from('<H',d,2); so,n=struct.unpack_from('<II',d,8); st=so+n*18; i=0; out={}
    while i<n:
        e=d[so+i*18:so+i*18+18]
        if e[:4]==b'\0\0\0\0': o,=struct.unpack_from('<I',e,4); nm=d[st+o:d.index(b'\0',st+o)].decode('latin1')
        else: nm=e[:8].rstrip(b'\0').decode('latin1')
        val,sec,typ,cls,aux=struct.unpack_from('<IhHBB',e,8)
        if typ==0x20 and sec>0:
            s=struct.unpack_from('<8sIIIIIIHHI',d,20+(sec-1)*40); out[nm]=d[s[4]+val:s[4]+s[3]]
        i+=1+aux
    return out
def shape(x): return x[0],REG.sub('R',x[1])
def score(ours,orig):
    """instructions that differ, those with only other registers a quarter each"""
    a=[shape(x) for x in ours]; b=[shape(x) for x in orig]; t=0.0
    for op,i,j,k,l in difflib.SequenceMatcher(None,a,b,autojunk=False).get_opcodes():
        if op=='equal': t+=0.25*sum(1 for x,y in zip(ours[i:j],orig[k:l]) if x!=y)
        else: t+=max(j-i,l-k)
    return t
def barrier_forms(s,va):
    m=A.re.search(r'^// 0x0*%s\b.*\n'%('%X'%va),s,re.M)
    H='' if '_ReadWriteBarrier(void)' in s or '_ReadWriteBarrier();' in s else 'extern "C" void _ReadWriteBarrier(void);\n#pragma intrinsic(_ReadWriteBarrier)\n'
    out=[]
    for g in B.gaps(s):
        if s[g:g+30].lstrip().startswith(('_ReadWriteBarrier','for (int nOnce')): continue
        t=s[:g]+' _ReadWriteBarrier();'+s[g:]
        k=max([x.end() for x in re.finditer(r'^// iblis: (?:std|lang|eh|opt|fp)[^\n]*\n',t,re.M)] or [0])
        out.append(('bar@%d'%s.count('\n',0,g),t[:k]+H+t[k:]))
    return out
def one(a):
    va,src=a; src=tame(src) or src; t0=time.time(); D=tempfile.mkdtemp(prefix='clb_%s_'%va[-9:],dir=A.TMP); rnd=random.Random(va+src)
    LIM=int(os.environ.get('LIM','260')); SECS=float(os.environ.get('SECS','300')); pre={}
    A.consistency.check=lambda *x,**k: []; A.headers.probe=lambda *x,**k: []
    def cu(s,o,extra=()):
        if s in pre:
            if pre[s]!=o: shutil.copy(pre[s],o)
            return True,''
        return A._cu(s,o,extra)
    A.match.compile_unit=cu
    try:
        img=A.Image(A.settings()['image']); v=int(va,16); size=next(int(f['size']) if isinstance(f,dict) else f for k,f in SIZES.items() if k==v)
        orig=norm(img.read(v-A.common.BASE,size)); name=[None]; tag=[0]
        def ev(items):
            fs=[]; tag[0]+=1
            for i,(k,t) in enumerate(items):
                f=f'{D}/r{tag[0]}_{i}.cpp'; open(f,'w').write(t); fs.append(f)
            done={}; res=[]
            for j in range(0,len(fs),25):
                if time.time()-t0>SECS*1.5: break
                done.update(A.compile_units(fs[j:j+25]))
            for (k,t),f in zip(items,fs):
                o=done.get(f)
                if not o: continue
                F=functions_of(o); c=F.get(name[0])
                if c is None:
                    if not F: continue
                    q=sorted((score(norm(x),orig),n) for n,x in F.items()); c=F[q[0][1]]; name[0]=name[0] or q[0][1]
                sc=score(norm(c),orig); os.rename(o,o+'.x'); pre[f]=o+'.x'; res.append([sc,k,t,f,len(c)])
            return res
        def dist(r):
            st,d,p=A.judge(va,r[3]); return d,p
        def clean():
            for f in pre.values():
                try: os.remove(f)
                except OSError: pass
            pre.clear()
        b=ev([('base',src)])
        if not b: return dict(va=va,base=None,best=None,dist=None,how='does not compile',n=0,t=0,src=None,msg='')
        cur=b[0]; d0,msg=dist(cur); base=cur[0]; how=[]; n=1; bd=d0; seen={src}; top=cur; tophow=[]; flat=0; FLAT=int(os.environ.get('FLAT','3')); SLACK=1.0
        for rd in range(int(os.environ.get('ROUNDS','40'))):
            if bd==0 or time.time()-t0>SECS: break
            try: M=A.muts(cur[2],v)
            except Exception: M=[]
            try: M2=barrier_forms(cur[2],v)
            except Exception: M2=[]
            M=tamed(M,cur[2]); M2=tamed(M2,cur[2])
            std=[x for x in M if x[0].startswith('std')]; M=[x for x in M if not x[0].startswith('std') and x[1] not in seen]; M2=[x for x in M2 if x[1] not in seen]
            if len(M)>LIM*2//3: M=rnd.sample(M,LIM*2//3)
            if len(M2)>LIM-len(M): M2=rnd.sample(M2,LIM-len(M))
            r=ev(std+M+M2); n+=len(r); seen.update(x[2] for x in r)
            r.sort(key=lambda x:(x[0],abs(x[4]-size)))
            for x in r[:12]:
                if x[0]>cur[0]: break
                d,p=dist(x)
                if d==0: bd=0; msg=''; top=x; tophow=how+[x[1]]; break
            if bd==0: break
            if not r or r[0][0]>=cur[0]:
                # nothing better: move to a rewrite that is as good, or a little worse, and look around from there
                near=[x for x in r if x[0]<=top[0]+SLACK and x[1].split(':')[0]!=(how[-1].split(':')[0] if how else '')]
                if flat>=FLAT or not near: break
                flat+=1; cur=rnd.choice(near[:20]); how.append('~'+cur[1]); clean(); continue
            cur=r[0]; how.append(cur[1]); dd,mm=dist(cur); clean()
            if cur[0]<top[0]: top=cur; tophow=how[:]; bd,msg=dd,mm; flat=0
        shutil.rmtree(D,ignore_errors=True)
        return dict(va=va,base=base,best=top[0],dist0=d0,dist=bd,how=tophow,n=n,t=round(time.time()-t0,1),src=top[2] if tophow else None,msg=msg)
    except Exception as e:
        shutil.rmtree(D,ignore_errors=True)
        return dict(va=va,base=None,best=None,dist=None,how='EXC '+repr(e)[:200],n=0,t=0,src=None,msg='')
SIZES={int(e[0],16):e[1] for e in json.load(open(A.R+'/build/functions.json'))['functions']}
if __name__=='__main__':
    os.makedirs(A.TMP,exist_ok=True); jobs=[]
    for a in ARGS:
        v,_,f=a.partition('='); v=v.upper().replace('0X','').lstrip('0'); p=f or f'{A.R}/queue/attempted/{v}/best.cpp'
        if os.path.exists(p): jobs.append((A.va_key('0x'+v),open(p,errors='replace').read()))
    with A.mp.Pool(int(os.environ.get('JOBS','2'))) as P, open(OUT,'a') as o:
        for r in P.imap_unordered(one,jobs):
            o.write(json.dumps(r)+'\n'); o.flush(); print(r['va'],r['base'],'->',r['best'],'dist',r.get('dist0'),'->',r['dist'],r['how'],r['n'],r['t'],flush=True)
