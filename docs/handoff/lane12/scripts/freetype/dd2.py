import sys; sys.path.insert(0,'/root'); import bt
v,p=sys.argv[1:3]; A,l=bt.code(p,v,lambda n:'sub_0000000%s@'%v in n); B=bt.dis('0x'+v)
for (a,s),(b,t) in zip(A,B):
    if bt.nz(s)!=bt.nz(t): print('+%x %s | +%x %s'%(a,s,b,t))
