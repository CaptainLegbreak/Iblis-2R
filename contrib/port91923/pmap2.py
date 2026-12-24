import pickle,collections,difflib,bisect,json,os,sys
(A,FA,SA),(BB,FB,SB)=pickle.load(open('A.pkl','rb')),pickle.load(open('B.pkl','rb')); BASE=0x140000000
to,back={},{}
def add(a,b):
    if a in to or b in back: return 0
    to[a]=b; back[b]=a; return 1
ga,gb=collections.defaultdict(list),collections.defaultdict(list)
for T,g in((A,ga),(BB,gb)):
    for a,v in T.items(): g[v[0],v[1]].append(a)
for k,v in ga.items():
    if k[0]>=24 and len(v)==1 and len(gb.get(k,()))==1: add(v[0],gb[k][0])
sa,sb=sorted(A),sorted(BB); ia={v:i for i,v in enumerate(sa)}; ib={v:i for i,v in enumerate(sb)}
same=lambda a,b:A[a][:2]==BB[b][:2]
near={}   # changed pairs
def grow():
    while 1:
        n=len(to); v=collections.defaultdict(collections.Counter)
        for a,b in to.items():
            for x,y in zip(A[a][2],BB[b][2]):
                if x[2] in A and y[2] in BB and same(x[2],y[2]): v[x[2]][y[2]]+=1
        for a,b in near.items():
            for x,y in near[a][1]:
                if x in A and y in BB and same(x,y): v[x][y]+=1
        for x,c in v.items():
            m=c.most_common(2)
            if len(m)==1 or m[0][1]>4*m[1][1]: add(x,m[0][0])
        allp=dict(to); allp.update({a:q[0] for a,q in near.items()})
        for a,b in allp.items():
            for d in(1,-1):
                i,j=ia[a]+d,ib[b]+d
                while 0<=i<len(sa) and 0<=j<len(sb) and sa[i] not in to and sb[j] not in back and same(sa[i],sb[j]): add(sa[i],sb[j]); i+=d; j+=d
        if len(to)==n: return
grow(); print('same code',len(to),flush=True)
def sim(a,b):
    x=[t for t,_ in A[a][3]]; y=[t for t,_ in BB[b][3]]
    if not x or not y: return 0,[]
    m=difflib.SequenceMatcher(None,x,y,autojunk=False)
    if m.real_quick_ratio()<.5 or m.quick_ratio()<.5: return 0,[]
    bl=m.get_matching_blocks(); r=[]
    for i,j,l in bl:
        for k in range(l):
            p,q=A[a][3][i+k][1],BB[b][3][j+k][1]
            if p and q and p[0]==q[0]: r.append((p[1],q[1]))
    return 2*sum(l for _,_,l in bl)/(len(x)+len(y)),r
for rnd in range(4):
    n0=len(near); cand=collections.defaultdict(set); nb=set(back)|{q[0] for q in near.values()}
    # same place in address order between the same neighbours, and what paired code calls at the same place
    P=dict(to); P.update({a:q[0] for a,q in near.items()})
    ks=[a for a in sa if a in P]
    for u,w in zip(ks,ks[1:]):
        gi=sa[ia[u]+1:ia[w]]
        if not gi or len(gi)>12: continue
        lo,hi=ib[P[u]],ib[P[w]]
        if 0<hi-lo<=16: gj=sb[lo+1:hi]
        else: gj=sb[lo+1:lo+len(gi)+2]+sb[max(0,hi-len(gi)-1):hi]
        for x in gi:
            for y in gj:
                if y not in nb: cand[x].add(y)
    for a,b in P.items():
        L=zip(((x[1],x[2]) for x in A[a][2]),((y[1],y[2]) for y in BB[b][2])) if a in to else ()
        for x,y in L:
            if x[1] in A and y[1] in BB and x[1] not in P and y[1] not in nb: cand[x[1]].add(y[1])
        if a in near:
            for x,y in near[a][1]:
                if x in A and y in BB and x not in P and y not in nb: cand[x].add(y)
    got=[]
    for a,c in cand.items():
        if a in to: continue
        for b in c:
            if abs(A[a][0]-BB[b][0])>max(A[a][0],BB[b][0])*.5: continue
            if len(A[a][3])>6000: continue
            s,r=sim(a,b)
            if s>=.6: got.append((s,a,b,r))
    ub=set(back)|{q[0] for q in near.values()}
    for s,a,b,r in sorted(got,key=lambda q:-q[0]):
        if a in to or a in near or b in ub: continue
        near[a]=(b,r,s); ub.add(b)
    grow()
    for a in list(near):
        if a in to or near[a][0] in back: del near[a]
    print('round',rnd,'same',len(to),'changed',len(near),flush=True)
    if len(near)-n0<20: break
# the address map: functions, then whatever equal instructions use
v=collections.defaultdict(collections.Counter)
for a,b in to.items():
    for x,y in zip(A[a][2],BB[b][2]): v[x[2]][y[2]]+=3
for a,(b,r,s) in near.items():
    for x,y in r: v[x][y]+=1
M=dict(to); M.update({a:q[0] for a,q in near.items()}); amb={}
for x,c in v.items():
    if x in M: continue
    m=c.most_common(2)
    if len(m)==1 or m[0][1]>2*m[1][1]: M[x]=m[0][0]
    else: amb[x]=m
print('addresses',len(M),'ambiguous',len(amb))
pickle.dump((to,near,M,amb,v),open('map.pkl','wb'))
Q='/home/claude/iblis-dev/queue/matched/'; S={int(x,16)-BASE for x in os.listdir(Q) if len(x)==9}
c=collections.Counter(); z=collections.Counter()
for a,(n,st) in FA.items():
    if st=='frag': continue
    s='solved' if a in S else 'library' if st=='middleware' else 'open'
    k='same' if a in to else 'changed' if a in near else 'gone'
    c[s,k]+=1; z[s,k]+=n
for k in sorted(c): print(k,c[k],z[k])
print('91923 functions without a partner',sum(1 for b in FB if b not in back and b not in {q[0] for q in near.values()}))
