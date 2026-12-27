"""clb.py res.json out.json [lo hi maxsize secs]: climb from a draft: which functions stay calls, then small rewrites."""
import sys,os,re,json,time,random,difflib,collections,itertools
from multiprocessing import Pool
os.environ.setdefault('MSET','1234')
_a=sys.argv; sys.argv=['x','y','z.jsonl']; sys.path.insert(0,'/home/claude/iblis-2r/contrib')
_c=os.getcwd(); import automut; os.chdir('/home/claude/s/rfd'); sys.argv=_a
import run as RR,gen,judge,offs
from judge import *
W='/home/claude/s/rfd/wc'
def score(A):
    a=[x[0] for x in A[0]]; o=[x[0] for x in A[1]]
    def f(a): return len(a)+len(o)-2*sum(b.size for b in difflib.SequenceMatcher(None,a,o,autojunk=False).get_matching_blocks())
    r=f(a)
    if r:
        q=judge.stripdrop(A[0])
        if q: r=min(r,f([x[0] for x in q]))
    return r
class Cl:
    def __init__(s,x,secs):
        s.x=x; s.v=x['r']; s.d=f"{W}/{s.v}"; os.makedirs(s.d,exist_ok=True); s.n=0; s.end=time.time()+secs; s.seen={}
    def ev(s,ts):
        """[text] -> [score]"""
        res=[None]*len(ts); fs={}
        for i,t in enumerate(ts):
            if t is None: res[i]=9999; continue
            h=hash(t)
            if h in s.seen: res[i]=s.seen[h]; continue
            p=f'{s.d}/t{s.n}.cpp'; s.n+=1; open(p,'w').write(t); fs[p]=i
        ps=list(fs)
        for k in range(0,len(ps),16):
            if k and time.time()>s.end: 
                for p in ps[k:]: res[fs[p]]=9999
                break
            o=RR.compile_all(ps[k:k+16])
            for p in ps[k:k+16]:
                i=fs[p]; sc=9999
                if o.get(p):
                    try:
                        ob=judge.Obj(o[p]); y=judge.target(ob,p,s.v)
                        if y: b,rel=judge.ours(ob,y); sc=score((judge.decode(b,0x10000000,rel),judge.odec(s.v)))
                    except Exception: pass
                res[i]=sc; s.seen[hash(ts[i])]=sc
        for f in os.listdir(s.d): os.remove(f'{s.d}/{f}')
        return res
    def draft(s,keep,force,T,fx={},gx={}):
        try: D,t=RR.C.draft(s.v,s.x['d'],T,keep,force,fx,gx); return D,t
        except Exception: return None,None
    def binds(s,D,t):
        p=f'{s.d}/b.cpp'; open(p,'w').write(t); o=RR.compile_all([p]).get(p)
        if not o: return {},{},[],[]
        l=judge.loose(o,p,s.v); f={};g={}
        for n,c in l['bind'].items():
            key=judge.undecorate_base(n); e=D.ext.get(key) or D.ext.get(key.split('::')[-1])
            if e: (f if e[1]=='f' else g)[e[0]]='%09X'%max(c,key=c.get)
        return f,g,l['uo'],l['ua']
    def stageA(s):
        x=s.x; best=None; gen.Draft.FV='1'
        c=[]
        KN=((80100,0,0,None),(80101,0,0,None),(80100,1,0,None),(80100,0,1,None)) if RR.known.leakof(s.v) else ((160100,0,0,None),(160101,0,0,None))
        for T,ns,nf,av in KN+((100,0,0,None),(20100,0,0,None),(10100,0,0,None),(10101,0,0,None),(40100,0,0,None),(100,1,0,None),(100,0,1,None),(100,0,1,False),(100,1,1,False),(40,0,0,None),(40,0,0,False),(120,0,1,None),(300,0,1,None),(300,0,1,False),(1200,0,1,None)):
            RR.C.nosoft=bool(ns); RR.C.nofull=bool(nf); RR.C.asv=av; D,t=s.draft((),(),T); c.append((T,D,t,(bool(ns),bool(nf),av)))
        r=s.ev([z[2] for z in c]); i=min(range(len(c)),key=lambda i:r[i]); T,D,t,ns=c[i]; RR.C.nosoft,RR.C.nofull,RR.C.asv=ns; sc=r[i]; keep=(); s.hist=[('T%d%s%s%s'%(T,'n'*ns[0],'p'*ns[1],'a' if ns[2] is False else ''),sc)]
        if D and sc>0:
            fv=[]
            for q in ('','12','2'):
                gen.Draft.FV=q; fv.append((q,)+s.draft((),(),T))
            q=s.ev([z[2] for z in fv]); gen.Draft.FV='1'
            if min(q)<sc: k=q.index(min(q)); sc=q[k]; gen.Draft.FV,D,t=fv[k]; s.hist.append(('fv'+fv[k][0],sc))
        while sc>0 and time.time()<s.end and D and D.order:
            vs=sorted(D.order,key=lambda v:(D.order[v],-gen.length(v)))[:48]
            c=[(v,)+s.draft(keep+(v,),(),T) for v in vs]; r=s.ev([z[2] for z in c])
            i=min(range(len(c)),key=lambda i:r[i])
            if r[i]>=sc: break
            # take all that help alone, if together they are better
            good=[c[j][0] for j in range(len(c)) if r[j]<sc]
            if len(good)>1:
                D2,t2=s.draft(keep+tuple(good),(),T); q=s.ev([t2])[0]
                if q<r[i]: D,t,sc,keep=D2,t2,q,keep+tuple(good); s.hist.append(('keep %d'%len(good),sc)); continue
            D,t,sc,keep=c[i][1],c[i][2],r[i],keep+(c[i][0],); s.hist.append(('keep '+c[i][0],sc))
        s.D,s.t,s.sc,s.keep,s.T=D,t,sc,keep,T
        s.fx,s.gx,s.uo,s.ua=s.binds(D,t) if t else ({},{},[],[])
        if t and (s.fx or s.gx):
            for pl in (False,True):
                gen.Draft.PLAIN=pl
                try: D2,t2=s.draft(keep,(),T,s.fx,s.gx)
                finally: gen.Draft.PLAIN=False
                q=s.ev([t2])[0] if t2 else 9999
                if q<=sc: s.D,s.t,s.sc=D2,t2,q; break
        return s.sc
import dmut
def allmuts(t,v):
    out=dmut.dm(t)
    try: out+=automut.muts(t,int(v,16))
    except Exception: pass
    u=set(); r=[]
    for k,x in out:
        if x not in u and x!=t: u.add(x); r.append((k,x))
    return r
def fix(s,t):
    """moved members, constants, dropped parameters"""
    out=[]
    p=f'{s.d}/f.cpp'; open(p,'w').write(t); o=RR.compile_all([p]).get(p)
    if o:
        ob=judge.Obj(o); y=judge.target(ob,p,s.v)
        if y:
            b,rel=judge.ours(ob,y); a=judge.decode(b,0x10000000,rel); q=judge.odec(s.v)
            ch,same=offs.deltas(a,q); t2,n1=offs.shift(t,ch,same); c2,s2=offs.imms(a,q); t3,n2=offs.lits(t2,c2,s2)
            if n1: out.append(('moved',t2))
            if n2: out.append(('const',t3))
            out+=offs.pads(t,ch)
            if n2 and n1: out.append(('const only',offs.lits(t,c2,s2)[0]))
    try: U=offs.unused(t,s.v)
    except Exception: U=None
    if U and U[0]:
        un,ps,(h0,h1)=U
        for k in range(1,min(3,len(un)+1)):
            for S in itertools.combinations(un,k):
                if min(S)<=3: out.append(('drop%s'%(S,),t[:h0]+', '.join(q for i,q in enumerate(ps) if i not in S)+t[h1:]))
    return out[:32]
def stageB(s,lim=160):
    rnd=random.Random(int(s.v,16)); t,sc=s.t,s.sc; stall=0
    while sc>0 and time.time()<s.end:
        F=fix(s,t); r=s.ev([x for _,x in F])
        if r and min(r)<sc: i=r.index(min(r)); sc=r[i]; t=F[i][1]; s.hist.append((F[i][0],sc)); continue
        M=allmuts(t,s.v); 
        D=[m for m in M if re.match(r'files|str|noas|as|nohalt|fld|dec|kret|wid|dw|tmp|loc|cast|del|sig|com|swp|mv|padd|ifs|inl|vret|mem',m[0])]; O=[m for m in M if m not in D]
        rnd.shuffle(O); rnd.shuffle(D); M=(D[:lim]+O)[:lim+60]
        r=s.ev([x for _,x in M])
        if not r or min(r)>=sc: break
        i=r.index(min(r)); b=M[i]
        # several independent gains at once: apply the other gains one by one by name
        sc=r[i]; t=b[1]; s.hist.append((b[0],sc))
        good=sorted((r[j],M[j][0]) for j in range(len(M)) if r[j]<s.sc and j!=i)[:6]
        for _,k in good:
            N=[x for x in allmuts(t,s.v) if x[0]==k][:3]
            if not N: continue
            q=s.ev([x for _,x in N])
            if min(q)<sc: sc=min(q); t=N[q.index(sc)][1]; s.hist.append((k,sc))
        s.sc=sc
    s.t,s.sc=t,sc
def one(a):
    x,secs,mb=a; t0=time.time()
    s=Cl(x,secs)
    try:
        if x.get('src0'):
            s.t=x['src0']; s.D=None; s.keep=x.get('keep',()); s.T=x.get('T'); s.sc=sc=s.ev([s.t])[0]; s.hist=[('from',sc)]
        else: sc=s.stageA()
        if s.t is None: return dict(r=x['r'],err='nodraft')
        # redraft with what was found
        a0=s.sc
        if sc<=mb and sc>0: stageB(s)
        n=len(judge.odec(s.v)); f={}; st=None
        if s.sc==0:
            import near
            p=f'{near.OUT}/{s.v}.cpp'; open(p,'w').write(s.t); st,o=near.cmp(p,s.v)
            if st!='EQUAL' and ('has no address marker' in o or 'say why it must differ' in o): st,o=near.fixmk(p,s.v,o)
            if st!='EQUAL' and 'dropped stack argument' in o:
                import flat
                t2=flat.hoist(s.t)
                if t2!=s.t:
                    open(p,'w').write(t2); s2,o2=near.cmp(p,s.v)
                    if s2!='EQUAL' and ('has no address marker' in o2 or 'say why it must differ' in o2): s2,o2=near.fixmk(p,s.v,o2)
                    if s2=='EQUAL': st,o=s2,o2
                    else: open(p,'w').write(s.t)
            s.hist.append((st,o[-1500:] if st!='EQUAL' else ''))
        dc=None
        if 0<s.sc<=8:
            try:
                p=f'{s.d}/z.cpp'; open(p,'w').write(s.t); ob=RR.compile_all([p]).get(p); ob=judge.Obj(ob); y=judge.target(ob,p,s.v); b,rel=judge.ours(ob,y); dc=judge.addcands((judge.decode(b,0x10000000,rel),judge.odec(s.v)))
            except Exception as e: dc=repr(e)[:80]
        if s.sc==0 or True:
            try: s.fx2=s.binds(s.D,s.t)
            except Exception: s.fx2=({},{},[],[])
        return dict(r=s.v,st=st,dc=dc,d=x['d'],osize=x.get('osize'),n=n,A=a0,sc=s.sc,keep=s.keep,T=s.T,hist=s.hist,fx=s.fx2[0],gx=s.fx2[1],uo=['%09X'%q for q in s.fx2[2]],ua=s.fx2[3],src=s.t,secs=round(time.time()-t0,1))
    except Exception as e:
        import traceback
        return dict(r=x['r'],err=traceback.format_exc()[-300:])
    finally:
        import shutil; shutil.rmtree(s.d,ignore_errors=True)
if __name__=='__main__':
    if sys.argv[1].endswith('l'):
        B={}
        for l in open(sys.argv[1]):
            y=json.loads(l)
            if y.get('src') and y.get('sc',99)<=float(os.environ.get('RS','10')): y['src0']=y['src']; y['ratio']=1-y['sc']/200; B[y['r']]=y
        xs=list(B.values())
    else: xs=[x for x in json.load(open(sys.argv[1])) if 'ratio' in x]
    lo,hi,mx,secs=[float(q) for q in sys.argv[3:7]]; J=int(os.environ.get('JOBS','4'))
    done=json.load(open('done.json')); out=sys.argv[2]; had=set()
    if os.path.exists(out): had={json.loads(l)['r'] for l in open(out)}
    xs=[x for x in xs if lo<=x['ratio']<hi and x['osize']<=mx and x['r'] not in done and x['r'] not in had]; xs.sort(key=lambda x:x['osize']*(1.05-x['ratio']))
    print(len(xs),flush=True)
    with Pool(J,RR.init) as p, open(out,'a') as f:
        for y in p.imap_unordered(one,[(x,secs,float(os.environ.get('MB','60'))) for x in xs]):
            f.write(json.dumps(y)+'\n'); f.flush()
            if 'err' in y: print(y['r'],y['err'][-100:].replace('\n',' '),flush=True)
            else: print(y['r'],y['n'],y['hist'][0][1],y['A'],'->',y['sc'],y['st'],y['secs'],flush=True)
