"""vecclimb.py secs VAs : like arrclimb.py, with a switch per unaligned load or store too (aligned form)"""
import sys,time,random,os; sys.path.insert(0,'/home/claude/scripts'); from arrsweep import *
LS=re.compile(r'\b_mm_(load|store)u_(ps|si128|pd)\b(?!\s*\(\s*float\s*const|\s*\(const float\* p\);)')
def app(s,ms,nl,c):
    # loads first, by occurrence, with same length edits applied from the end
    occ=[m for m in LS.finditer(s)]
    k=len(ms); t=conv(s,[m for m,b in zip(ms,c[:k]) if b]); 
    i=[-1]
    def r(m):
        i[0]+=1; return f'_mm_{m[1]}_{m[2]}' if c[k+i[0]] else m[0]
    return LS.sub(r,t)
if __name__=='__main__':
  S=float(sys.argv[1])
  for v in sys.argv[2:]:
    try:
      f=f'work/{v}/permbest.cpp' if os.path.exists(f'work/{v}/permbest.cpp') else f'queue/attempted/{v}/best.cpp'
      s=open(f).read()
      if 'emmintrin.h' not in s and 'xmmintrin.h' not in s and 'extern "C"' in s: 
          s2=re.sub(r'(?m)^typedef union __declspec\(intrin_type\).*\n','',s); s2=re.sub(r'(?m)^extern "C" .*_mm_\w+\(.*\);\n','',s2); s2=re.sub(r'union __declspec\(intrin_type\) __declspec\(align\(16\)\) \w+\s*\{[^}]*\};\n','',s2); s='#include <emmintrin.h>\n'+s2
      ms=cands(s); nl=len(LS.findall(s)); k=len(ms)+nl
      if not k: continue
      TT=Target('0x'+v); dr=markers(f); d='/root/s/perm/w/a'+v; os.makedirs(d,exist_ok=True); seen={}; random.seed(3); K=len(ms)
      def ev(L):
        L=[c for c in dict.fromkeys(L) if c not in seen]
        for i in range(0,len(L),40):
            P=L[i:i+40]
            for c,x in zip(P,evalb(TT,d,[app(s,ms,nl,c) for c in P],dr)): seen[c]=x
      t=time.time(); ev([(0,)*k,(1,)*k,(0,)*K+(1,)*nl,(1,)*K+(0,)*nl]+[tuple(random.randint(0,1) for _ in range(k)) for _ in range(18)]+[tuple(random.randint(0,1) for _ in range(K))+(1,)*nl for _ in range(18)])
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
      b=min(seen,key=seen.get); print(v,K,nl,'was',round(seen[(0,)*k],2),'now',round(seen[b],2),len(seen),flush=True)
      open(f'/tmp/arr/{v}.cpp','w').write(app(s,ms,nl,b))
    except Exception as x: print(v,'error',repr(x)[:80],flush=True)
