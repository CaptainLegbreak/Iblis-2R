# vv.py VA NAMESUBSTR files... : score whole-file variants, sorted
import sys,os; A=sys.argv[:]; C=os.getcwd(); sys.path.insert(0,'/root')
from bt import *
import shutil
va,nm=A[1:3]; V=[];F={}
for f in A[3:]:
    f=os.path.join(C,f); t=os.path.basename(f).replace('.','_'); q='/root/x/ft/probe/vv_%s_%s.cpp'%(va,t); shutil.copy(f,q); V.append(q);F[q]=os.path.basename(f)
R=compile_units(V)
for s,q in sorted((str(score(R[q],va,lambda n:nm in n)) if R[q] else 'ERR',q) for q in V): print(F[q],s)
