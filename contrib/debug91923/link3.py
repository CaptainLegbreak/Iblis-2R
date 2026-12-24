import pickle,collections,math,sys
E1,E2,Z1,Z2=pickle.load(open('ev.pkl','rb')); FT=pickle.load(open('feats.pkl','rb'))
good,fnas,calls,lam=pickle.load(open('harvest.pkl','rb'))
one,z=pickle.load(open('bridge.pkl','rb')); p95,_=pickle.load(open('pairs.pkl','rb'))
def own(E,F,f,dbg):
    c=set(F.get(f,()))
    if dbg: c={x for x in c}
    for k,t in E.get(f,()):
        if k in 'si' and not(k=='s' and t.startswith(('BC_ASSERT','Assertion Failed','D:\\jenkins'))): c.add((k,t))
    return c
O2={f:own(E2,FT[2],f,0) for f in Z2}; O1={f:own(E1,FT[1],f,1) for f in Z1}
df2=collections.Counter(x for v in O2.values() for x in v); df1=collections.Counter(x for v in O1.values() for x in v)
# asserts' own line numbers and the like exist only in Debug: a feature counts only if both builds know it
for f in O1: O1[f]={x for x in O1[f] if x in df2}
for f in O2: O2[f]={x for x in O2[f] if x in df1}
W={x:math.log(2+40000/(df2[x]+df1[x]/6)) for x in df2 if x in df1}
C1={f:[t for k,t in v if k in 'cf' and t not in lam] for f,v in E1.items()}; C2={f:[t for k,t in v if k in 'cf'] for f,v in E2.items()}
R1,R2=collections.defaultdict(set),collections.defaultdict(set)
for f,v in C1.items():
    for t in v: R1[t].add(f)
for f,v in C2.items():
    for t in v: R2[t].add(f)
inv=collections.defaultdict(list)
for f,v in O1.items():
    for x in v:
        if df1[x]<=60: inv[x].append(f)
pr,rv={},{}
ex={}
def exp(d):
    if d in ex: return ex[d]
    s=set(O1[d]); cur=[d]; seen={d}
    for _ in range(4):
        cur=[t for c in cur for t in dict.fromkeys(C1.get(c,())) if t not in seen and not seen.add(t) and len(C1.get(t,()))<80]
        if len(seen)>600: break
        for c in cur: s|=O1.get(c,set())
    ex[d]=s; return s
w=lambda s:sum(W[x] for x in s)
def score(d,r):
    a,b=O1[d],O2[r]; 
    if not b or Z2[r]>1.3*Z1.get(d,0)+20: return 0,0,0
    wa,wb=w(a),w(b); cov_r=w(b&exp(d))/wb; cov_d=w(a&b)/wa if wa else 0
    # paired callees seen from both sides add evidence
    ca={pr[t] for t in C1.get(d,()) if t in pr}; cb={t for t in C2.get(r,()) if t in rv}
    k=len(ca&cb); n=len(ca|cb)
    pa={pr[t] for t in R1.get(d,()) if t in pr}; pb={t for t in R2.get(r,()) if t in rv}
    k2=len(pa&pb)
    s=(cov_r*cov_d)**.5; e=w(a&b)+5*k+4*k2
    if n: s=(s*(wa+wb)/2+6*k)/((wa+wb)/2+6*max(k,len(cb)*.7+len(ca)*.3))
    s*=min(1,1.15*Z1.get(d,1)/Z2[r])**.5      # unoptimised code is hardly ever the smaller one
    return s,e,k+k2
def cands(r):
    v=collections.Counter()
    for x in O2[r]:
        for d in inv.get(x,()): v[d]+=W[x]
    c=[d for d,_ in v.most_common(25)]
    for t in C2.get(r,()):
        if t in rv and len(R1[rv[t]])<=40: c+=R1[rv[t]]
    for t in R2.get(r,()):
        if t in rv: c+=C1.get(rv[t],())[:200]
    s=set(c); up=set(s)
    for _ in range(3):
        up={p for d in up if len(R1.get(d,()))<=4 for p in R1.get(d,())}; s|=up
    return {d for d in s if d not in pr and d not in lam}
todo=[r for r in O2 if O2[r] or C2.get(r)]
def by_callers():
    """small shared functions: the callee that turns up in the same linked callers"""
    n1=collections.Counter(); n2=collections.Counter(); co=collections.defaultdict(collections.Counter)
    for d,r in pr.items():
        A_=set(C1.get(d,())); B_=set(C2.get(r,()))
        for x in A_: n1[x]+=1
        for y in B_: n2[y]+=1
        for x in A_:
            for y in B_:
                if Z2.get(y,0)<=1.3*Z1.get(x,0)+20: co[x][y]+=1
    # callers' own offsets (a caller may hold the call inlined away): recall on the Release side decides
    c=[]
    for x,q in co.items():
        L=sorted(((k/n2[y]*.6+k/n1[x]*.4,k,y) for y,k in q.items()),reverse=True)[:3]
        s,k,y=L[0]
        if k>=4 and k/n2[y]>=.6 and k/n1[x]>=.3 or k==3 and s>.95:
            if len(L)>1 and L[1][0]>s-.12: continue
            fa,fb=O1.get(x,set()),O2.get(y,set())
            if fb and fa and not (fa&fb): continue
            c.append((s*math.log(2+k),k,x,y))
    n=0
    for s_,k,x,y in sorted(c,reverse=True):
        if pr.get(x)==y: how[x]='callers'; continue
        ox,oy=pr.get(x),rv.get(y)
        if ox is not None and (how.get(x) in('callers','seed') or co[x][ox]*2>k): continue
        if oy is not None and (how.get(oy) in('callers','seed') or co[oy][y]*2>k): continue
        if ox is not None: del pr[x]; del rv[ox]
        if oy is not None: del pr[oy]; del rv[y]
        pr[x]=y; rv[y]=x; how[x]='callers'; n+=1
    return n
how={}
# half of the independent pairs start it, the other half checks it
SEED='--all' in sys.argv; ck={}
for i,(a95,(d,_)) in enumerate(sorted(z.items())):
    r=p95.get(a95)
    if r is None: continue
    if (SEED or i%2==0): 
        if r not in rv and d not in pr: pr[d]=r; rv[r]=d; how[d]='seed'
    else: ck[a95]=(d,_)
z=ck
import os
if os.path.exists('table_pairs.pkl'):
    for d,r in pickle.load(open('table_pairs.pkl','rb')).items():
        if d not in pr and r not in rv: pr[d]=r; rv[r]=d; how[d]='seed'
# Release's own assert helpers and the runtime have no counterpart worth a vote
BAN={r for a,r in p95.items() if a in (0x7C0350,0x7C0E10,0x156ED20,0x156E26C)}
for r in BAN:
    if r in rv: del pr[rv[r]]; del rv[r]
for f in C2: C2[f]=[t for t in C2[f] if t not in BAN]
print('seeds',len(pr))
for big in range(6):
    n00=len(pr)
    for it in range(12):
        prop=collections.defaultdict(list); n0=len(pr)
        for r in todo:
            if r in rv: continue
            L=[]
            for d in cands(r):
                s,e,k=score(d,r)
                if s>.5 and e>=(13 if it<2 else 9): L.append((s*min(1,e/25)**.1,s,e,d))
            L.sort(reverse=True)
            if not L: continue
            m=L[0]; 
            if m[1]<(.8 if it==0 else .7 if it<3 else .6): continue
            if len(L)>1 and L[1][0]>m[0]-(.08 if it<3 else .06): continue
            prop[m[3]].append((m[0],r))
        for d,L in prop.items():
            L.sort(reverse=True)
            if len(L)==1 or L[1][0]<L[0][0]-.06: pr[d]=L[0][1]; rv[L[0][1]]=d
        c=collections.Counter()
        for a95,(d,_) in z.items():
            r=p95.get(a95)
            if r in rv: c['agree' if rv[r]==d else 'differ']+=1
        print(it,len(pr),dict(c),flush=True); pickle.dump(pr,open('link2.pkl','wb'))
        if len(pr)-n0<100: break
    print('callers',big,by_callers(),len(pr),flush=True); pickle.dump(pr,open('link2.pkl','wb')); pickle.dump(how,open('how.pkl','wb'))
    if len(pr)-n00<60: break
bad=[(hex(p95[a]),hex(d),hex(rv[p95[a]])) for a,(d,_) in z.items() if p95.get(a) in rv and rv[p95[a]]!=d]; print(bad)
for r,d,q in bad[:12]:
    r,d,q=(int(x,16) for x in(r,d,q)); print(hex(r),Z2[r],'bridge',hex(d),Z1.get(d),[round(x,2) for x in score(d,r)],'ours',hex(q),Z1.get(q),[round(x,2) for x in score(q,r)], q in C1.get(d,()), d in C1.get(q,()))
pickle.dump((O1,O2,C1,C2),open('graph.pkl','wb'))
