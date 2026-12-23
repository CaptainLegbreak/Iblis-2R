import sys; sys.path.insert(0,'/root'); import bt,difflib,re
v,p=sys.argv[1:3]; A,l=bt.code(p,v,lambda n:'sub_0000000%s@'%v in n); B=bt.dis('0x'+v)
a=[re.sub(r'^(j\w+) .*',r'\1',bt.nz(t)) for _,t in A]; b=[re.sub(r'^(j\w+) .*',r'\1',bt.nz(t)) for _,t in B]; k0=0
for op,i,j,k,m in difflib.SequenceMatcher(None,a,b,autojunk=False).get_opcodes():
    if op!='equal':
        print('%-60s | %s'%(' ; '.join('+%x %s'%x for x in A[i:j][:6]),' ; '.join('+%x %s'%x for x in B[k:m][:6]))); k0+=1
        if k0>int(sys.argv[3]): break
