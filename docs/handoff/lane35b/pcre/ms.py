# ms.py name out secs EDIT.py [start json {"modes":{},"na":[],"rs":[]}] : anneal over callee modes (p,b,n), noalias on prototypes, __restrict on locals of the target
import sys,json,time,random,math; os_=__import__('os'); os_.environ.setdefault('MASK','1')
from clib import *; import specs; from concurrent.futures import ProcessPoolExecutor as P
n,out,bud,ed=sys.argv[1:5]; bud=float(bud); exec(open(ed).read())
def src(st):
    M=dict(st[0]); t=E(G.gen(n,modes=M,**specs.base(n,M))[0]); va='%016X'%G.FN[n]
    for f in st[1]: t=re.sub(r'^(?!static|typedef|#|extern|//|__decl|return)(\w[^{;=\n]*\b%s\([^{\n]*\);\s*// 0x)'%re.escape(f),r'__declspec(noalias) \1',t,flags=re.M)
    i=t.index('// 0x'+va+'\n'); H,T=t[:i],t[i:]
    for v in st[2]: T=re.sub(r'^(\s*(?:const |struct |register )*\w+ )\*\s*(%s)\b(?=\s*[;=])'%v,r'\1* __restrict \2',T,count=1,flags=re.M)
    return H+T
def one(st):
    try: return score(n,src(st),'ms%s_%d'%(n[:9],os.getpid()))
    except BaseException as e: return (0,0,repr(e)[:100])
if __name__=='__main__':
    t,o,i=G.gen(n,**specs.base(n)); D=[x for x in o if x in G.FN and x!=n]; I_=[x for x in i if x not in D and x!=n]
    va='%016X'%G.FN[n]; names=sorted(set(re.findall(r'^(?!static|typedef|#|extern|//|return)\w[^{;=\n]*?\b(\w+)\([^{\n]*\);\s*// 0x',E(t),re.M)))
    T=t[t.index('// 0x'+va+'\n'):]; loc=sorted(set(m[1] for m in re.finditer(r'^\s*(?:const |struct |register )*\w+ \*\s*(\w+)\s*[;=]',T,re.M)))
    print(D,names,loc)
    J=json.loads(sys.argv[5]) if len(sys.argv)>5 else {}
    cur=(tuple(sorted(J.get('modes',{}).items())),frozenset(J.get('na',names)),frozenset(J.get('rs',[]))); seen={}; T0=time.time(); W=int(os.environ.get('W','4'))
    def nb_(s):
        M=dict(s[0]); a=set(s[1]); r=set(s[2])
        for _ in range(random.choice((1,1,2,3))):
            x=random.random()
            if x<.45 and D:
                d=random.choice([y for y in D+I_ if y not in ('sljit_emit_fast_enter','sljit_emit_fast_return')]); m=random.choice(('pbb' if os.environ.get('NON') else 'pbbnf') if d in D and d!='add_list_to_class' else 'pf'); M.pop(d,None)
                if m!='p' and d not in os.environ.get('NOB','').split(','): M[d]=m
            elif x<.8: a^={random.choice(names)}
            elif loc: r^={random.choice(loc)}
        return (tuple(sorted(M.items())),frozenset(a),frozenset(r))
    with P(W) as ex:
        b=one(cur); print('base',b,flush=True); best=(b[0],cur); c=b[0]
        while time.time()-T0<bud and best[0]<(1.0009 if os.environ.get('MASK') else 1):
            N=[]; tries=0
            while len(N)<W*2 and tries<500:
                tries+=1; s=nb_(cur)
                if s not in seen: seen[s]=0; N.append(s)
            if not N: break
            R=list(ex.map(one,N)); j=max(range(len(N)),key=lambda j:R[j][0]); te=.006*(1-(time.time()-T0)/bud)+.0005
            if R[j][0]>=c or random.random()<math.exp((R[j][0]-c)/te): cur=N[j]; c=R[j][0]
            if c>best[0]:
                best=(c,cur); print(round(time.time()-T0),R[j],json.dumps(dict(modes=dict(cur[0]),na=sorted(cur[1]),rs=sorted(cur[2]))),flush=True); open(out,'w').write(src(cur))
            elif random.random()<.06: cur,c=best[1],best[0]
        print('end',len(seen))
