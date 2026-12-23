# vfx.py VA FILE EXACTNAME < variants
import sys; sys.path.insert(0,'/root')
from bt import *
va,p,nm=sys.argv[1:4]; s=open(p).read(); V=[]
for i,b in enumerate(sys.stdin.read().split('\n%%\n')):
    t=s
    for pr in b.strip('\n').split('\n@@\n'):
        a,c=pr.split('\n=>\n') if '\n=>\n' in pr else (pr.replace('\n=>',''),'')
        if a not in t: print('no',i,a[:50])
        t=t.replace(a,c)
    q='/root/x/ft/probe/vf_%s_%d.cpp'%(va,i); open(q,'w').write(t); V.append(q)
R=compile_units(V)
for i,q in enumerate(V): print(i,score(R[q],va,lambda n:n==nm) if R[q] else 'ERR')
