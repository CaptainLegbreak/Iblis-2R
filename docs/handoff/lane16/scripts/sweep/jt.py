import sys,struct,json,bisect
sys.path.insert(0,'/root/sweep'); import xref as X, capstone
D=X.D;B=X.B; md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64); F={int(e[0],16):e for e in X.J['functions']}
A=[l[0] for l in X.L]
print(F.get(0x1407762A0), hex(A[bisect.bisect_right(A,0x1407762A0)]))
a,l=0x1407762A0,F[0x1407762A0][1]; t=list(md.disasm_lite(D[X.off(a-B):X.off(a-B)+l],a)); print([hex(q[0])+' '+q[2]+' '+q[3] for q in t if q[2]=='ret' or (q[2]=='jmp' and not q[3].startswith('0x'))],'end',hex(a+l))
for a,n in((0x14028C420,0x90),(0x140B3B610,0x110),(0x141268900,0x90),(0x1414A87D0,0x80)):
    print('==%X'%a); 
    for q in md.disasm_lite(D[X.off(a-B):X.off(a-B)+n],a): print('%X %s %s'%(q[0],q[2],q[3]),end=' ; ')
    print(); print(D[X.off(a-B)+0x40:X.off(a-B)+n].hex())
