# evalf.py VA files... : score many files at once
import sys,os
A=sys.argv; sys.argv=A[:1]; sys.path.insert(0,'/root/s/perm')
from perm import *
def ev(v,texts):
    T=Target('0x'+v); d=f'/root/s/perm/w/{v}_e'; os.makedirs(d,exist_ok=True); p=f'{d}/b.cpp'; open(p,'w').write(texts[0]); dr=markers(p)
    r=[]
    for k in range(0,len(texts),32): r+=evalb(T,d,texts[k:k+32],dr)
    shutil.rmtree(d,ignore_errors=True); return r
if __name__=='__main__':
    v=A[1]; print(list(zip(A[2:],ev(v,[open(f'{R}/work/{v}/{f}.cpp').read() for f in A[2:]]))))
