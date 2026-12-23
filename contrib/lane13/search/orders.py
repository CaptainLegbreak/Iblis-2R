# orders.py VA src [max]: tries every order of the lines between '//<<' and '//>>'; writes work/VA/ord.cpp (the best)
import sys,os,itertools,random
A=sys.argv; sys.argv=A[:1]; sys.path.insert(0,'/root/s/perm')
from perm import *
v,src=A[1],A[2]; mx=int(A[3]) if len(A)>3 else 800
s=open(f'{R}/work/{v}/{src}.cpp').read(); i=s.index('//<<'); i=s.index('\n',i)+1; j=s.rindex('\n',0,s.index('//>>'))+1
L=s[i:j].splitlines(True); P=list(itertools.permutations(range(len(L)))); random.seed(1)
if len(P)>mx: P=random.sample(P,mx)
cl=lambda t: ''.join(l for l in t.splitlines(True) if l.strip() not in('//<<','//>>'))
T=Target('0x'+v); d=f'/root/s/perm/w/{v}_o'; os.makedirs(d,exist_ok=True)
p=f'{d}/base.cpp'; open(p,'w').write(cl(s)); dr=markers(p); best=[]
for k in range(0,len(P),32):
    t=[cl(s[:i]+''.join(L[x] for x in q)+s[j:]) for q in P[k:k+32]]
    best=sorted(best+list(zip(evalb(T,d,t,dr),P[k:k+32],t)))[:8]
for q,o,_ in best: print(round(q,3),o)
open(f'{R}/work/{v}/ord.cpp','w').write(best[0][2]); shutil.rmtree(d,ignore_errors=True)
