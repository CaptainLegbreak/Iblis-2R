"""shrink.py VA NEAR ZERO [out] : keep only the differing hunks that the zero needs"""
import sys,difflib; sys.path[:0]=['/home/claude/scripts']
from combo import *
va,a,b=sys.argv[1:4]; A=open(a).read().splitlines(True); B=open(b).read().splitlines(True)
while 1:
    ops=[o for o in difflib.SequenceMatcher(None,A,B,autojunk=False).get_opcodes() if o[0]!='equal']
    C=[''.join(B[:k]+A[i:j]+B[l:]) for _,i,j,k,l in ops]; S=ev(va,C,4,4); g=[c for c,s in zip(C,S) if s<=0.01]
    if not g: break
    B=g[0].splitlines(True)
open(sys.argv[4] if len(sys.argv)>4 else b,'w').write(''.join(B)); print(''.join(x for x in difflib.unified_diff(A,B,n=0)))
