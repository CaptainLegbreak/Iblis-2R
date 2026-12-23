# mixes two near misses: scores random subsets of the edits between BASE and HIT, keeps the best. inter.py VA BASE HIT OUT
import sys,os,itertools,random
H=os.path.dirname(os.path.abspath(__file__)); sys.path[:0]=[H,os.path.dirname(H)]
import steps,automut,reduce as R
os.makedirs(automut.TMP,exist_ok=True)
v,b,h,o=sys.argv[1:5]; va=automut.va_key('0x'+v)
A=R.tok(open(b).read()); B=R.tok(open(h).read()); O=R.ops(A,B); C=[i for i,x in enumerate(O) if x[0]!='equal']
def mk(S): return ''.join(''.join(A[i:j] if (n in S or op=='equal') else B[k:l]) for n,(op,i,j,k,l) in enumerate(O))
V=[mk({c}) for c in C]+[mk(set(p)) for p in itertools.combinations(C,2)]
random.seed(1); V+=[mk(set(random.sample(C,random.randint(3,len(C)-1)))) for _ in range(400)]
print(len(C),len(V)); best=None
from collections import Counter
cnt=Counter()
for i in range(0,len(V),24):
    for r in steps.ev(va,[(0,t) for t in V[i:i+24]]):
        cnt[r[0]]+=1
        if best is None or r[0]<best[0]: best=r; open(o,'w').write(r[2]); print(r[:2],flush=True)
    if best[0]==0: break
print(sorted(cnt.items(),key=lambda x:str(x))[:8])
