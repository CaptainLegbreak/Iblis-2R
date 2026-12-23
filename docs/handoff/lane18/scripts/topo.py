"""topo.py VA BASE [secs] : BASE holds a block between //< and //> made of lines `@name dep,dep : statement`; hill-climbs over the statement order"""
import sys,random,time,os; sys.path.insert(0,'/root/s/perm')
from perm import evalb,Target,markers
v,b=sys.argv[1:3]; T=float(sys.argv[3]) if len(sys.argv)>3 else 90; random.seed(int(sys.argv[4]) if len(sys.argv)>4 else 1)
s=open(b).read(); i=s.index('//<'); j=s.index('//>'); ops=[]; 
for l in s[i:j].split('\n')[1:]:
    if '@' in l: a,st=l.split(' : ',1); n,*d=a.strip()[1:].split(); ops.append((n,set(d[0].split(',')) if d else set(),st))
D={n:d for n,d,_ in ops}; St={n:t for n,_,t in ops}; base=[n for n,_,_ in ops]
ok=lambda o: all(D[x]<=set(o[:k]) for k,x in enumerate(o))
mk=lambda o: s[:i]+''.join('            '+St[x]+'\n' for x in o)+s[j+3:].lstrip('\n')
TT=Target('0x'+v); d='/root/s/perm/w/t'+v; os.makedirs(d,exist_ok=True); open('/tmp/topo0.cpp','w').write(mk(base)); dr=markers('/tmp/topo0.cpp')
seen={}; 
def ev(L):
    L=[o for o in dict.fromkeys(map(tuple,L)) if o not in seen]
    for k in range(0,len(L),40):
        for o,x in zip(L[k:k+40],evalb(TT,d,[mk(o) for o in L[k:k+40]],dr)): seen[o]=x
def rnd():
    o=[];r=set(base)
    while r: c=[x for x in r if D[x]<=set(o)]; x=random.choice(c); o.append(x); r.discard(x)
    return o
def mut(o):
    for _ in range(50):
        p=list(o); 
        for _ in range(random.choice((1,1,2,3))): x=p.pop(random.randrange(len(p))); p.insert(random.randrange(len(p)+1),x)
        if ok(p): return p
    return list(o)
t=time.time(); ev([base]+[rnd() for _ in range(79)])
while time.time()-t<T:
    best=sorted(seen,key=seen.get)[:6]
    if seen[best[0]]==0: break
    ev([mut(random.choice(best)) for _ in range(60)]+[rnd() for _ in range(20)])
best=sorted(seen,key=seen.get)
print(len(seen),[round(seen[o],2) for o in best[:5]],' '.join(best[0])); open('/tmp/topo.cpp','w').write(mk(best[0]))
