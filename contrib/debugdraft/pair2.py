"""pair2.py [holdout%]: pair Release functions with Debug ones by strings, imports, constants, globals, callees, callers, order"""
import os,pickle,sys,json,collections,math,struct,bisect,time,random,re
import run,judge,ev2
B=0x140000000
def feats(E,imps,img):
    F={};C={};G={}
    rd=[(va,va+max(vs,rs)) for n,va,vs,rp,rs in img.secs if n=='.rdata']
    cache={}
    def cls(t):
        if t in cache: return cache[t]
        x=('g',t)
        if t in imps: x=('m',imps[t])
        else:
            try: b=img.read(t,200)
            except ValueError: b=b''
            m=re.match(rb'[\t\n\r\x20-\x7e]{4,}\0',b)
            if m: x=('s',m[0][:80])
            elif re.match(rb'[\t\n\r\x20-\x7e]{60}',b): x=('s',b[:80])
            else:
                m=re.match(rb'(?:[\t\n\r\x20-\x7e]\0){3,}\0\0',b)
                if m: x=('s',m[0][:80])
                elif any(a<=t<e for a,e in rd):
                    q=b[:8]
                    p=struct.unpack('<Q',q)[0] if len(q)==8 else 0
                    if p and not B<=p<B+0x20000000: x=('k',b[:4])
        cache[t]=x; return x
    for f,v in E.items():
        fs=set(); cs=[]; gs=set()
        for k,t in v:
            if k=='c': cs.append(t)
            elif k=='f': cs.append(t)
            elif k=='d':
                x=cls(t)
                if x[0]=='g': gs.add(t)
                else: fs.add(x)
            elif k=='i': fs.add(('i',t))
            elif k=='o': fs.add(('o',t))
        F[f]=fs; C[f]=list(dict.fromkeys(cs)); G[f]=gs
    return F,C,G
def rev(M):
    r=collections.defaultdict(set)
    for f,v in M.items():
        for t in v: r[t].add(f)
    return r
class Pairer:
    def __init__(s,P):
        E2,E1,i2,i1=pickle.load(open('ev2.pkl','rb'))
        s.F2,s.C2,s.G2=feats(E2,i2,judge.IMG); s.F1,s.C1,s.G1=feats(E1,i1,ev2.D)
        bad=lambda x: x[0]=='s' and (x[1].startswith((b'D:\\jenkins',b'BC_ASSERT',b'Assertion')))
        d2=collections.Counter(x for v in s.F2.values() for x in v); d1=collections.Counter(x for v in s.F1.values() for x in v)
        s.W={x:math.log(3e4/(d2[x]+d1[x]/4)+1) for x in d2 if x in d1 and not bad(x)}
        for x in list(s.W):
            if x[0] in 'io': s.W[x]*=.5
            if x[0]=='k': s.W[x]*=.5
        for F in (s.F1,s.F2):
            for f in F: F[f]={x for x in F[f] if x in s.W}
        s.inv=rev(s.F1); s.K2=rev(s.C2); s.K1=rev(s.C1); s.I2=rev(s.G2); s.I1=rev(s.G1)
        s.z2={int(k,16)-B:v['size'] for k,v in judge.FN.items() if v.get('size')}
        s.z1={d:max(1,v) for d,v in ((int(k,16)-B,v) for k,v in run.dsizes().items())}
        s.r2=sorted(s.F2); s.o2={r:i for i,r in enumerate(s.r2)}; s.r1=sorted(s.F1); s.o1={r:i for i,r in enumerate(s.r1)}
        s.P={r:d for r,d in P.items() if d in s.F1 and r in s.F2}; s.gm={}; s.S=collections.defaultdict(set)
        for r,d in s.P.items(): s.S[d].add(r)
        s.ex={}; s.cmc={}
    def exp(s,d):
        """features, callees and globals of d with what it could inline"""
        if d in s.ex: return s.ex[d]
        F=set(s.F1.get(d,())); G=set(s.G1.get(d,())); C=set(); cur=[d]; seen={d}
        for dep in range(4):
            nx=[]
            for c in cur:
                for t in s.C1.get(c,()):
                    C.add(t)
                    if t not in seen and s.z1.get(t,9999)<1500: seen.add(t); nx.append(t)
            cur=nx[:150]
            for c in cur: F|=s.F1.get(c,set()); G|=s.G1.get(c,set())
            if len(seen)>400: break
        s.ex[d]=(F,C,G); return s.ex[d]
    def globs(s):
        A=collections.defaultdict(set); Bb=collections.defaultdict(set); co=collections.Counter()
        for r,d in s.P.items():
            g2=s.G2.get(r,())
            if len(g2)>80: continue
            g1=s.exp(d)[2]
            if len(g1)>200: g1=s.G1.get(d,())
            for a in g1:
                if len(s.I1[a])<600: A[a].add(r)
            for b in g2: Bb[b].add(r)
        for r,d in s.P.items():
            g2=s.G2.get(r,())
            if len(g2)>80: continue
            g1=s.exp(d)[2]
            if len(g1)>200: g1=s.G1.get(d,())
            for a in g1:
                if a in A:
                    for b in g2: co[a,b]+=1
        by=collections.defaultdict(list)
        own=lambda a:s.I1[a]
        for (a,b),n in co.items():
            # functions that name it directly weigh more than ones that may inline it
            dn=sum(1 for r in A[a]&Bb[b] if a in s.G1.get(s.P[r],()))
            q=(n+dn)/2/(math.sqrt(len(Bb[b]))*math.sqrt(len(A[a])))*(1-.5/n)
            by[a].append((q,b))
        cand=[]
        for a,l in by.items():
            l.sort(reverse=True); q,b=l[0]
            if q>=.3 and (len(l)<2 or q>1.1*l[1][0]): cand.append((q,a,b))
        s.gm=dict(SEED); tk={b:a for a,b in SEED.items()}
        for q,a,b in sorted(cand,reverse=True):
            if b not in tk and a not in s.gm: tk[b]=a; s.gm[a]=b
        s.gr=tk
    def score(s,r,d):
        f2=s.F2[r]; f1=s.F1.get(d)
        if f1 is None: return 0,0
        z=s.z2.get(r,50); 
        F,C,G=s.exp(d)
        w=lambda q:sum(s.W[x] for x in q)
        g2={g for g in s.G2[r] if g in s.gr}; gm={s.gm[g] for g in G if g in s.gm}
        gd={s.gm[g] for g in s.G1[d] if g in s.gm}
        c2=[c for c in s.C2[r] if c in s.P or s.K2[c]]; cm=set()
        q=s.cmc.get(d)
        if q is None:
            q=set()
            for c in C: q|=s.S.get(c,set())
            s.cmc[d]=q
        cm=q
        known=[c for c in s.C2[r] if c in s.P]
        hc=[c for c in known if c in cm]
        wc=lambda c: 1+math.log(2000/max(1,len(s.K2[c]))+1)*.8
        gw=lambda g: 1+math.log(2000/max(1,len(s.I2[g]))+1)*.8
        hit=w(f2&F)+sum(gw(g) for g in g2&gm)+sum(map(wc,hc))
        tot=w(f2)+sum(map(gw,g2))+sum(map(wc,known))
        # Debug side: what d itself has must show up
        cd=set(); miss=0
        for c in s.C1[d]:
            q=s.S.get(c)
            if q:
                if q&set(s.C2[r]): cd|={c}
                elif s.z1.get(c,0)>250: miss+=1.5
        h1=w(f1&f2)+sum(gw(g) for g in g2&gd)+2*len(cd); t1=w(f1)+sum(gw(g) for g in gd)+2*len(cd)+miss
        # callers
        up=0; k2=[c for c in s.K2[r] if c in s.P]; 
        k1=s.K1[d]
        for c in k2[:40]:
            if s.P[c] in k1: up+=1
        upw=min(8,3*up*(1+math.log(20/(len(k1)+1)+1)))
        umiss=min(6,1.0*(min(len(k2),40)-up)) if k2 else 0
        # neighbours in the program
        o=s.o2[r]; nb=0
        i1=s.o1[d]
        for k in range(1,5):
            for q in (o-k,o+k):
                if 0<=q<len(s.r2) and s.r2[q] in s.P:
                    e=abs(s.o1.get(s.P[s.r2[q]],-10**6)-i1)
                    if e<=40: nb=max(nb,4*(1-e/60)*(1-k/10))
        rat=z/s.z1.get(d,1); pen=1 if rat<1.15 else (1.15/rat)
        ev=hit+upw+nb
        sc=(ev/(tot+umiss*.7+upw+nb+3))*((h1+upw+nb+2)/(t1+upw+nb+4))**.6*pen**.5
        return sc,ev
    def cands(s,r):
        v=collections.Counter()
        for x in s.F2[r]:
            q=s.inv.get(x,())
            if len(q)<=150:
                for d in q: v[d]+=s.W[x]
        for g in s.G2[r]:
            if g in s.gr:
                q=s.I1[s.gr[g]]
                if len(q)<=150:
                    for d in q: v[d]+=4
        for c in s.C2[r]:
            if c in s.P:
                q=s.K1[s.P[c]]
                if len(q)<=150:
                    for d in q: v[d]+=3
        for c in s.K2[r]:
            if c in s.P:
                for d in s.C1[s.P[c]][:120]:
                    v[d]+=2.5
        o=s.o2[r]
        for k in range(1,4):
            for q in (o-k,o+k):
                if 0<=q<len(s.r2) and s.r2[q] in s.P:
                    i=s.o1.get(s.P[s.r2[q]])
                    if i is not None:
                        for j in range(max(0,i-12),min(len(s.r1),i+13)): v[s.r1[j]]+=1.5/k
        c=[d for d,_ in v.most_common(45)]
        # what inlined the evidence may itself be the callee: add callers of the best
        for d in c[:12]:
            k=s.K1[d]
            if len(k)<=6: c+=k
        return dict.fromkeys(c)
    def best(s,r):
        l=[]
        used=s.P.values()
        for d in s.cands(r):
            if s.z1.get(d,0)<14: continue
            x,e=s.score(r,d)
            if d in s.S and s.S[d]-{r}: x*=.75
            l.append((x,e,d))
        l.sort(reverse=True)
        return l[:3]
S=None
SEED={int(a,16)-B:int(b,16)-B for a,b in json.load(open('maps.json'))['g'].items()}
def _b(rs): return [(r,S.best(r)) for r in rs]
def rounds(P,todo,n,mins=(.62,.55,.5,.45),mar=1.12,minev=9,log=print):
    global S
    from multiprocessing import Pool
    S=Pairer(P); new={}
    for i in range(n):
        t=time.time(); S.globs(); S.ex={}
        td=[r for r in todo if r not in S.P]
        with Pool(3) as p: res=[y for x in p.imap_unordered(_b,[td[i:i+60] for i in range(0,len(td),60)]) for y in x]
        ms=mins[min(i,len(mins)-1)]; acc=[]
        for r,l in res:
            if not l: continue
            x,e,d=l[0]; y=l[1][0] if len(l)>1 else 0
            if x>=ms and e>=minev and x>=mar*y or x>=ms-.12 and e>=minev and x>=1.35*y: acc.append((x,e,d,r))
        acc.sort(reverse=True); tk=set()
        k=0
        for x,e,d,r in acc:
            if d in tk: continue
            tk.add(d); S.P[r]=d; S.S[d].add(r); new[r]=(d,round(x,3),round(e,1)); k+=1
        log(i,'todo',len(td),'new',k,'globals',len(S.gm),round(time.time()-t)); sys.stdout.flush()
    return new,res
if __name__=='__main__':
    P={int(r,16)-B:int(d,16)-B for r,d in run.load().items()}
    ho=float(sys.argv[1]) if len(sys.argv)>1 else 0
    if ho:
        s_f2=pickle.load(open('ev2.pkl','rb'))[0]; random.seed(3); k=sorted(P); k=[r for r in k if r in s_f2]; h=set(random.sample(k,int(len(k)*ho/100))); Q={r:d for r,d in P.items() if r not in h}
        new,res=rounds(Q,sorted(h),2)
        ok=sum(P[r]==v[0] for r,v in new.items()); print('held',len(h),'paired',len(new),'right',ok)
        top=sum(bool(l) and l[0][2]==P[r] for r,l in res)
        print('best is right',top,len(res)); w=[S.score(r,P[r]) for r,l in res if l and l[0][2]!=P[r]]; print('right one not a candidate',sum(P[r] not in S.cands(r) for r,l in res), 'dead twin score',sum(x[0]<.1 for x in w))
        bins=collections.defaultdict(lambda:[0,0])
        for r,l in res:
            if not l: continue
            x,e,d=l[0]; y=l[1][0] if len(l)>1 else 0
            b=bins[(int(min(.6,x)*10),'e>=9' if e>=9 else 'e<9', 1.5 if x>1.5*y else 1.2 if x>1.2*y else 1)]; b[0]+=1; b[1]+=d==P[r]
        for b in sorted(bins): print(b,bins[b])
        for r,l in res[:200:9]:
            if l: print('%x'%r,S.z2[r],S.z1.get(P[r]),'want',[round(q,2) for q in S.score(r,P[r])],'best',[(round(x,2),round(e,1),d==P[r]) for x,e,d in l])
        for r,v in [x for x in new.items() if P[x[0]]!=x[1][0]][:12]: print('%x want %x got %x'%(r,P[r],v[0]),v[1:],S.score(r,P[r]))
    else:
        if len(sys.argv)>2:
            for q in sys.argv[2:]: P.update({int(r,16)-B:int(v[0],16)-B for r,v in json.load(open(q)).items() if int(r,16)-B not in P})
        o=json.load(open('../open.json')); todo=[r for r in S0] if 0 else sorted(int(k,16)-B for k in judge.FN)
        pickle.dump((P,todo),open('/tmp/x','wb'))
        E0=pickle.load(open('ev2.pkl','rb'))[0]; new,res=rounds(P,[r for r in todo if r in E0],int(os.environ.get('N','7')),mins=eval(os.environ.get('MINS','(.62,.55,.5,.45)')))
        S.globs(); json.dump({'%09X'%(a+B):'%09X'%(b+B) for a,b in S.gm.items()},open('p2g.json','w'))
        json.dump({'%09X'%(r+B):[['%09X'%(d+B),round(x,3),round(e,1)] for x,e,d in l] for r,l in res if l},open(os.environ.get('REST','p2rest.json'),'w'))
        json.dump({'%09X'%(r+B):['%09X'%(d+B),x,e] for r,(d,x,e) in new.items()},open(os.environ.get('OUT','p2.json'),'w'))
