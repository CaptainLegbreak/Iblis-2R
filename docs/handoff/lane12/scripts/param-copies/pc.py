# pc.py I N T : copies of parameters into locals, all subsets (<=4 params) or singles+all; reports improvements
import sys,json,time,itertools; I,N,LIM=int(sys.argv[1]),int(sys.argv[2]),float(sys.argv[3])
sys.path.insert(0,'/root'); sys.argv=['x']
from bt import *
R=json.load(open('/root/x/nm/all.json')); R=[r for r in R if r[3]!=r[4] or r[1]<=12]; R.sort(key=lambda r:r[1]/r[5]); R=R[I::N]
op='/root/x/nm/pc.%d'%I; open(op,'a').close(); done={l.split('\t')[0] for l in open(op)}; out=open(op,'a')
def split(p):
    o=[];d=0;c=''
    for ch in p:
        if ch in '(<[{': d+=1
        if ch in ')>]}': d-=1
        if ch==',' and d==0: o.append(c); c=''
        else: c+=ch
    if c.strip(): o.append(c)
    return o
def sig(s,va):
    m=None
    for m in re.finditer(r'^[^\n]*0x0*%s\b[^\n]*\n'%va,s,re.M|re.I):
        t=s[m.end():]
        b=t.find('{'); sc=t.find(';')
        if b<0 or (0<=sc<b): continue
        h=t[:b]; 
        # parameter list = last top-level (...) before the brace or ctor initialiser
        o=h.find('(')
        if o<0 or 'template' in h[:o] and 0: continue
        d=0
        for k in range(o,len(h)):
            if h[k]=='(': d+=1
            if h[k]==')':
                d-=1
                if d==0: break
        if ':' in h[k:].replace('::',''): return None
        return m.end()+o+1,m.end()+k,m.end()+b+1
    return None
def variants(s,va):
    g=sig(s,va)
    if not g: return []
    a,b,c=g; P=split(s[a:b]); Q=[]
    for i,p in enumerate(P):
        p2=re.sub(r'//[^\n]*','',p).split('=')[0].strip()
        m=re.match(r'^(.*?[\s\*&])([A-Za-z_]\w*)$',p2,re.S)
        if not m or '(' in p2 or '[' in p2 or m.group(2) in('int','char','short','long','float','double','bool'): continue
        ty=m.group(1).strip()
        if '&&' in ty: continue
        Q.append((i,ty,m.group(2)))
    ks=list(range(len(Q))); subs=[]
    if len(ks)<=3: subs=[x for n in range(1,len(ks)+1) for x in itertools.combinations(ks,n)]
    else: subs=[(k,) for k in ks]+[x for x in itertools.combinations(ks,2)][:10]+[tuple(ks)]
    V=[]
    for x in subs:
        P2=list(P); ins=''
        for k in x:
            i,ty,nm=Q[k]; P2[i]=re.sub(r'\b%s\b(?!.*\b%s\b)'%(nm,nm),nm+'_p',P[i],flags=re.S); ins+='\n    %s %s = %s_p;'%(ty,nm,nm)
        V.append((x,s[:a]+','.join(P2)+s[b:c]+ins+s[c:]))
    return V
T=time.time()
os.makedirs('/root/x/pc',exist_ok=True)
R=[r for r in R if r[0] not in done]
for i in range(0,len(R),12):
    Q=[];M=[]
    for r in R[i:i+12]:
        s=open('queue/attempted/%s/best.cpp'%r[0]).read()
        for j,(x,t) in enumerate(variants(s,r[0])):
            q='/root/x/pc/%s_%d.cpp'%(r[0],j); open(q,'w').write(t); Q.append(q); M.append((r,x,q))
    C=compile_units(Q) if Q else {}
    B={}
    for r,x,q in M:
        if not C.get(q): continue
        try: sc=score(C[q],r[0],lambda n,z=r[2]:n==z)[0]
        except Exception: continue
        if r[0] not in B or sc<B[r[0]][0]: B[r[0]]=(sc,x,q)
    for r in R[i:i+12]:
        b=B.get(r[0]); out.write('%s\t%d\t%s\n'%(r[0],r[1],json.dumps(b)))
        if b and b[0]<r[1]: shutil.copy(b[2],'/root/x/nm/win_%s.cpp'%r[0])
    out.flush()
    for r,x,q in M:
        for e in ('.cpp','.obj'):
            try: os.remove(q[:-4]+e)
            except OSError: pass
    if time.time()-T>LIM: break
print(I,'left',len(R)-i-12)
