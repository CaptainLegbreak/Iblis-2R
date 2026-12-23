import sys; sys.path.insert(0,'/root'); import bt,difflib,re
v,p,name,n=sys.argv[1:5]; A,l=bt.code(p,v,lambda q:q==name); B=bt.dis('0x'+v)
z=lambda t:re.sub(r'^(j\w+) .*',r'\1',bt.nz(t)); a=[z(t) for _,t in A]; b=[z(t) for _,t in B]; k0=0; print(l)
for op,i,j,k,m in difflib.SequenceMatcher(None,a,b,autojunk=False).get_opcodes():
    if op!='equal':
        print('%-60s | %s'%(' ; '.join('+%x %s'%x for x in A[i:j][:7]),' ; '.join('+%x %s'%x for x in B[k:m][:7]))); k0+=1
        if k0>=int(n): break
