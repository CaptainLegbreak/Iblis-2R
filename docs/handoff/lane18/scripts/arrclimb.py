"""arrclimb.py secs VAs : hill climb over which local vectors are arrays of one"""
import sys,time,random,os; sys.path.insert(0,'/home/claude/scripts'); from arrsweep import *
S=float(sys.argv[1])
for v in sys.argv[2:]:
  try:
    f=f'work/{v}/permbest.cpp' if os.path.exists(f'work/{v}/permbest.cpp') else f'queue/attempted/{v}/best.cpp'
    s=open(f).read(); ms=cands(s); k=len(ms); 
    if not k: continue
    TT=Target('0x'+v); dr=markers(f); d='/root/s/perm/w/a'+v; os.makedirs(d,exist_ok=True); seen={}; random.seed(3)
    def ev(L):
        L=[c for c in dict.fromkeys(L) if c not in seen]
        for i in range(0,len(L),40):
            P=L[i:i+40]
            for c,x in zip(P,evalb(TT,d,[conv(s,[m for m,b in zip(ms,c) if b]) for c in P],dr)): seen[c]=x
    t=time.time(); ev([(0,)*k,(1,)*k]+[tuple(random.randint(0,1) for _ in range(k)) for _ in range(38)])
    while time.time()-t<S and len(seen)<2**k:
        b=sorted(seen,key=seen.get)[:5]
        if seen[b[0]]==0: break
        L=[]
        for _ in range(40):
            c=list(random.choice(b))
            for _ in range(random.choice((1,1,2,3))): q=random.randrange(k); c[q]^=1
            L.append(tuple(c))
        n0=len(seen); ev(L)
        if len(seen)==n0: ev([tuple(random.randint(0,1) for _ in range(k)) for _ in range(20)])
    b=min(seen,key=seen.get); print(v,k,'was',round(seen[(0,)*k],2),'now',round(seen[b],2),len(seen),flush=True)
    os.makedirs('/tmp/arr',exist_ok=True); open(f'/tmp/arr/{v}.cpp','w').write(conv(s,[m for m,q in zip(ms,b) if q]))
  except Exception as x: print(v,'error',repr(x)[:80],flush=True)
