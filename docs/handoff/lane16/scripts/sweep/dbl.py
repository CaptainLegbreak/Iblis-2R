import sys,struct,json
sys.path.insert(0,'/root/sweep'); import xref as X, capstone
D=X.D;B=X.B; pe=X.pe; rva,sz=struct.unpack_from('<II',D,pe+24+112+24); o=X.off(rva); P=sorted(struct.unpack_from('<III',D,o+12*i) for i in range(sz//12))
F={int(e[0],16):e for e in X.J['functions']}
def u(r):
    q=X.off(r); v=D[q]; n=D[q+2]; f=v>>3; ex=''
    if f&4: ex=' chained to %X'%(struct.unpack_from('<I',D,q+4+2*((n+1)&~1))[0]+B)
    elif f&3: ex=' handler %X'%(struct.unpack_from('<I',D,q+4+2*((n+1)&~1))[0]+B)
    return 'flags %d prolog %d codes %d%s'%(f,D[q+1],n,ex)
for lo,hi in((0x70d00,0x71500),(0xed600,0xeda80)):
    for b,e,x in P:
        if lo<=b<hi or lo<e<=hi: print('%X-%X (%d) %s  list %s'%(b+B,e+B,e-b,u(x),F.get(b+B)))
    print()
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64); md.skipdata=True
for a in(0x1400712f1-24,0x14007135b-20,0x1400ed7b7-24,0x1400ed860-20):
    print('--'); [print('%X %s %s'%(q[0],q[2],q[3])) for q in md.disasm_lite(D[X.off(a-B):X.off(a-B)+48],a)]
print([ (f,F[f]) for f in (0x1407e3410,)])
