# hill climb with the smooth judge (sdj.py): steps.py LIST|VA[,VA] OUT [rounds]. Sources: SRC=<file> (one VA), IN=<jsonl>, else best.cpp of the attempt.
# Every round tries all rewrites of automut (MSET), mutE and the vanishing loops on the current source, keeps the best, then stacks the other gains.
import sys,os,json,re,random,time,tempfile,shutil,multiprocessing as mp
H=os.path.dirname(os.path.abspath(__file__)); R=os.path.dirname(os.path.dirname(H))
sys.path[:0]=[R+'/contrib',R+'/tools',H]
import automut,mutE,runpy
A0=automut.muts
import runV; V0=runV.muts; automut.muts=A0
import sdj; sdj.install(automut)
import common,match,consistency,headers
from automut import compile_units
_cu=automut._cu
# The verifier refuses a target with _ReadWriteBarrier() or a hand-written volatile access in it (2026-12-22), so no rewrite may add one; LEVERS=1 allows them.
BANNED=re.compile(r'_ReadWriteBarrier\(\)\s*;|\bvolatile\b|\bSample[AB]_E\(|\bLoadB\(|\bRaw_L<|__iso_volatile')
def body(t):
    t=t.replace('extern "C" void _ReadWriteBarrier();','')
    # a counter declared volatile and the interlocked intrinsics are ordinary source
    t=re.sub(r'(?m)^[^\n;]*_Interlocked\w+\([^\n]*$','',re.sub(r'(?m)^\s*(?:volatile (?:unsigned )?(?:long|int|short|char)|(?:unsigned )?(?:long|int|short|char) volatile) \w+;','',t))
    return re.sub(r'(?m)^template\s*<[^\n]*(SampleA_E|SampleB_E|LoadB|Raw_L)[^\n]*$','',re.sub(r'//[^\n]*','',t))
def banned(t): return len(BANNED.findall(body(t)))
# a local that is set and never used (C4189) is refused too
def unused(t):
    b=re.sub(r'//[^\n]*','',t); return sum(1 for m in set(re.findall(r'(?m)^\s+(?:const )?[\w:<>]+(?: [\w:<>]+)*[\s*&]+(?:const )?(\w+)(?: = [^;\n]+|\([^;\n]*\))?;',b)) if len(re.findall(r'\b%s\b'%re.escape(m),b))==1)
def allm(s,va):
    if os.environ.get('LEVERS')!='1':
        n=banned(s); u=unused(s); return [x for x in _allm(s,va) if banned(x[1])<=n and unused(x[1])<=u]
    return _allm(s,va)
def _allm(s,va):
    out=[]
    for tag,f in (('',A0),('E',mutE.mutsE),('V',V0)):
        try: M=f(s,va)
        except Exception as e: continue
        for k,t in M:
            if tag=='E':
                p=mutE.PRE.replace('extern "C" void _ReadWriteBarrier(void);\n#pragma intrinsic(_ReadWriteBarrier)\n','')
                i=t.find(p); j=t.find(p,i+1) if i>=0 else -1
                if j>=0: t=t[:j]+t[j+len(p):]
            if tag=='V' and t.count('int VanishingLoop(int n)')>1:
                d=re.search(r'static __forceinline int VanishingLoop[^\n]*\n',t); t=t[:d.end()]+t[d.end():].replace(d[0],'')
            out.append((tag+k,t))
    return out
def ev(va,items):
    D=tempfile.mkdtemp(prefix='cl_%s_'%va[-9:],dir=automut.TMP); pre={}
    consistency.check=lambda *x,**k: []; headers.probe=lambda *x,**k: []
    def cu(s,o,extra=()):
        if s in pre:
            if pre[s] is None: return False,'x'
            if pre[s]!=o: shutil.copy(pre[s],o)
            return True,''
        return _cu(s,o,extra)
    match.compile_unit=cu
    fs=[]
    for i,(k,t) in enumerate(items): f=f'{D}/m{i}.cpp'; open(f,'w').write(t); fs.append(f)
    done={}
    for j in range(0,len(fs),25): done.update(compile_units(fs[j:j+25]))
    res=[]
    for (k,t),f in zip(items,fs):
        o=done.get(f)
        if not o: continue
        os.rename(o,o+'.x'); pre[f]=o+'.x'
        st,d,p=automut.judge(va,f)
        res.append((d,k,t,p))
    shutil.rmtree(D,ignore_errors=True)
    return res
def evj(a): return ev(*a)
def climb(va,src,rounds,mapf,lim,log=lambda *x:None):
    t0=time.time(); r=ev(va,[('base',src)])
    if not r: return dict(va=va,base=None,best=None,how='nocompile',n=0,t=0,src=None,msg='')
    b=r[0]; cur=b; how=[]; n=0; rnd=random.Random(1); seen=set()
    for q in range(rounds):
        M=[x for x in allm(cur[2],int(va,16)) if x[1] not in seen]
        if len(M)>lim: M=rnd.sample(M,lim)
        seen.update(x[1] for x in M)
        ch=[M[i:i+25] for i in range(0,len(M),25)]
        R=[x for l in mapf(evj,[(va,c) for c in ch]) for x in l]; n+=len(R)
        R.sort(key=lambda x:x[0])
        log(q,len(M),cur[0],'->',[(x[0],x[1]) for x in R[:4]])
        if not R or R[0][0]>=cur[0]: break
        cur=R[0]; how.append(cur[1])
        if cur[0]==0: break
        if time.time()-t0>float(os.environ.get('SECS','900')): break
    return dict(va=va,base=b[0],best=cur[0],how='+'.join(how),n=n,t=round(time.time()-t0,1),src=cur[2] if cur[0]<b[0] else None,msg=cur[3])
def go(j): return climb(j[0],j[1],j[2],map,j[3])
if __name__=='__main__':
    os.makedirs(automut.TMP,exist_ok=True); L=sys.argv[1]; rounds=int(sys.argv[3]) if len(sys.argv)>3 else 8; lim=int(os.environ.get('LIM','600')); J=int(os.environ.get('JOBS','4'))
    vs=[l.strip() for l in open(L)] if os.path.exists(L) else L.split(',')
    IN={x['va']:x['src'] for x in map(json.loads,open(os.environ['IN'])) if x.get('src')} if os.environ.get('IN') else {}
    out=sys.argv[2]; have={json.loads(l)['va'] for l in open(out)} if os.path.exists(out) and len(vs)>1 else set()
    def src(v):
        if os.environ.get('SRC'): return open(os.environ['SRC']).read()
        if v in IN: return IN[v]
        p=f'{automut.R}/queue/attempted/{v}/best.cpp'
        return open(p,errors='replace').read() if os.path.exists(p) else None
    with mp.Pool(J) as P, open(out,'a') as o:
        if len(vs)==1:
            r=climb(automut.va_key('0x'+vs[0]),src(vs[0]),rounds,lambda f,x:P.imap_unordered(f,x),lim,lambda *x:print(*x,flush=True)); it=[r]
        else: it=P.imap_unordered(go,[(automut.va_key('0x'+v),src(v),rounds,lim) for v in vs if v and v not in have and src(v)])
        for r in it:
            r['va']=automut.short(r['va']); o.write(json.dumps(r)+'\n'); o.flush(); print(r['va'],r['base'],'->',r['best'],r['how'],r['n'],r['t'],r['msg'][:60],flush=True)
