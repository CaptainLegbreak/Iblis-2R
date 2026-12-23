# pv.py VA variants.py : variants.py defines gen()->{name:text}; scores all in batches, prints best
import sys,os,runpy; sys.path.insert(0,'/root/s/perm')
v=sys.argv[1]; V=runpy.run_path(sys.argv[2])['gen']()
from perm import *
T=Target('0x'+v); d=f'/root/s/perm/w/pv{v}'; os.makedirs(d,exist_ok=True); k=list(V); p=f'{d}/base.cpp'; open(p,'w').write(V[k[0]]); dr=markers(p)
r=[]
for i in range(0,len(k),32): r+=zip(evalb(T,d,[V[x] for x in k[i:i+32]],dr),k[i:i+32])
for s,x in sorted(r)[:int(os.environ.get('TOP','8'))]:
    print(round(s,2),x); open(f'{R}/work/{v}/pv_{x}.cpp','w').write(V[x])
