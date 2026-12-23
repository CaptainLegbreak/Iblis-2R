import json,sys,bisect
sys.path.insert(0,'/root/sweep'); import xref as X, capstone
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64)
add=dict(json.load(open('/root/sweep/add.json'))); r={x[0]:x for x in json.load(open('/root/sweep/newfn.json'))}
A=[l[0] for l in X.L]
for a,n in sorted(add.items()):
    x=r[a]; i=bisect.bisect_right(A,a)
    pfx=0x140EAF200<=a<0x140ED6000
    b=X.D[X.off(a-X.B)+n:X.off(a-X.B)+n+6].hex()
    if pfx and n>9 and len(x[5])>0 and set(b)<={'c'}: continue
    d=[q[2]+' '+q[3] for q in md.disasm_lite(X.D[X.off(a-X.B):X.off(a-X.B)+24],a)][:3]
    print('%X %d %s al%d after %s refs%d %s | %s'%(a,n,x[2],a%16,b,len(x[5]),x[5][0],'; '.join(d)))
