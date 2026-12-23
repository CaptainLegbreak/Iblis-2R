# vd.py VA NAMESUBSTR file.cpp [n]: difference of a compiled variant (after vv.py)
import sys,re; sys.path.insert(0,'/root'); A=sys.argv[:]
import bt,difflib
v,nm,f=A[1:4]; n=int(A[4]) if len(A)>4 else 60
p='/root/x/ft/probe/vv_%s_%s.obj'%(v,f.replace('.','_')); A,l=bt.code(p,v,lambda q:nm in q); B=bt.dis('0x'+v)
z=lambda t:re.sub(r'^(j\w+) .*',r'\1',bt.nz(t)); a=[z(t) for _,t in A]; b=[z(t) for _,t in B]; print(l)
for op,i,j,k,m in difflib.SequenceMatcher(None,a,b,autojunk=False).get_opcodes():
    if op!='equal':
        for x in range(max(j-i,m-k)): print('%-58s | %s'%('+%x %s'%A[i+x] if i+x<j else '','+%x %s'%B[k+x] if k+x<m else ''))
        print('  --')
