# sa.py name src out seconds seed [start edits json] : annealing over edits (noalias, __restrict, empty loops) on a source; W workers
import sys,re,os,time,json,random,math; os.environ.setdefault('MASK','1')
from clib import *; from concurrent.futures import ProcessPoolExecutor as P
n,src,out,bud,seed=sys.argv[1:6]; bud=float(bud); T=open(src).read().split('\n'); va='%016X'%G.FN[n]
def cands():
    C=[]; inf=0; tg=0
    for i in range(1,len(T)):
        l=T[i]; p=T[i-1].rstrip()
        if re.match(r'^(?!static|typedef|#|extern|//|__decl|return)\w[^{;=]*\([^{]*\);\s*// 0x',l): C+=[('n',i,0)]*4
        if '// 0x'+va in p: tg=1
        if (tg or re.match(r'static[^;]*\)$',l)) and l.endswith(')') and not l.startswith((' ','#','/')):
            for k,m in enumerate(re.finditer(r'\*\s*(\w+)(?=[,)])',l)): C.append(('p',i,k))
        if l=='{' and re.match(r'^[\w][^;#]*\)$',p): inf=1; continue
        if l=='}': inf=0
        if inf and re.match(r'\s*(const |struct |register )*\w+ \*\s*\w+(\s*=[^;]*)?;',l): C+=[('r',i,0)]*2
        if not inf or not l.strip() or not re.search(r'([;{}]|\*/)$',p) or p.endswith('\\'): continue
        if re.match(r'\s*(else|case|default|/|\*|\}|\{|#|\w+:($|[^:])|DEFINE_COMPILER|(const |struct |unsigned |register )*\w+\s+\*?\w+(\s*=[^=;]*)?;|(const |struct |unsigned )*\w+ \*?\w+(, *\*?\w+)+;)',l): continue
        C+=[('l',i,0),('l',i,4)] if tg else [('l',i,0)]+([('l',i,4)] if os.environ.get('MAXL') else [])
    lim=os.environ.get('ONLY'); k0=[i for i,l in enumerate(T) if '// 0x'+va in l][-1]
    return [c for c in C if not lim or c[1]>k0]
def build(S):
    L=list(T); ins={}
    for k,i,x in S:
        if k=='n': L[i]='__declspec(noalias) '+L[i]
        elif k=='r': L[i]=re.sub(r'\*\s*(\w+)',r'* __restrict \1',L[i],count=1)
        elif k=='l': ins[i]='{ int zk; for (zk = 0; zk < %d; zk++) ; }'%x
    P_={}
    for k,i,x in S:
        if k=='p': P_.setdefault(i,set()).add(x)
    for i,xs in P_.items():
        c=[-1]
        def f(m): c[0]+=1; return '* __restrict '+m[1] if c[0] in xs else m[0]
        L[i]=re.sub(r'\*\s*(\w+)(?=[,)])',f,L[i])
    return '\n'.join((ins[i]+'\n'+l) if i in ins else l for i,l in enumerate(L))
def one(S):
    try:
        r=score(n,build(S),'sa%s_%d'%(seed,os.getpid())); m=int(r[0]*1000)/1000 if 0 else r[0]; return r
    except BaseException as e: return (0,0)
if __name__=='__main__':
    random.seed(int(seed)); C=cands(); U=sorted(set(C)); T0=time.time(); W=int(os.environ.get('W','4'))
    cur=frozenset(tuple(x) for x in json.loads(sys.argv[6])) if len(sys.argv)>6 else frozenset()
    seen={}
    with P(W) as ex:
        b=one(cur); best=(b[0],cur); print('base',b,len(U),flush=True); c=b[0]
        while time.time()-T0<bud and best[0]<(1.0009 if os.environ.get('MASK') else 1):
            N=[]
            while len(N)<W*3:
                s=set(cur); r=random.random()
                for _ in range(1 if r<.6 else 2):
                    if s and random.random()<.3: s.discard(random.choice(sorted(s)))
                    else: s^={random.choice(C)}
                s=frozenset(s)
                if sum(1 for x in s if x[0]=='l')>int(os.environ.get('MAXL','99')): continue
                if s not in seen: seen[s]=None; N.append(s)
            R=list(ex.map(one,N)); 
            for s,r in zip(N,R): seen[s]=r[0]
            j=max(range(len(N)),key=lambda j:R[j][0]+random.random()*1e-7); f=(time.time()-T0)/bud; te=.003*(1-f)+.0003
            if R[j][0]>=c or random.random()<math.exp((R[j][0]-c)/te): cur=N[j]; c=R[j][0]
            if c>best[0]:
                best=(c,cur); print(round(time.time()-T0),R[j],json.dumps(sorted(cur)),[T[i].strip()[:40] for _,i,_ in sorted(cur)][-1:],flush=True); open(out,'w').write(build(cur))
            elif random.random()<.05: cur=best[1]; c=best[0]
    print('end',len(seen),best[0])
