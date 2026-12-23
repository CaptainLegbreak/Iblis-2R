# xd.py VA: unwind info of a function, its C++ unwind map and the code of its funclets
import where
import sys,struct; import idx,capstone
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64)
S=[(s[2],s[3],s[4],s[1]) for s in idx.secs]
def rd(rva,n):
    for b,l,o,_ in S:
        if b<=rva<b+max(l,0): return idx.img[o+rva-b:o+rva-b+n]
    raise SystemExit('no %X'%rva)
va=int(sys.argv[1],16)-0x140000000
pd=[s for s in idx.secs if s[0].startswith(b'.pdata')][0]
for o in range(pd[4],pd[4]+pd[3]-11,12):
    a,b,c=struct.unpack_from('<III',idx.img,o)
    if a==va: break
h=rd(c,4); fl=h[0]>>3; n=h[2]; p=c+4+2*((n+1)&~1); print('unwind %X flags %d codes %d'%(c,fl,n))
if fl&3:
    hd,data=struct.unpack('<II',rd(p,8)); print('handler %X data %X'%(0x140000000+hd,data))
    d=struct.unpack('<I',rd(p+4,4))[0]
    fi=struct.unpack('<9I',rd(d,36)); print([hex(x) for x in fi])
    if fi[0]&0xFFFFFF00==0x19930500:
        for i in range(fi[1]):
            st,ac=struct.unpack('<iI',rd(fi[2]+8*i,8)); print('state',i,'->',st,'action %X'%(0x140000000+ac))
            for q in md.disasm(rd(ac,64),0x140000000+ac):
                print('   %X %s %s'%(q.address,q.mnemonic,q.op_str))
                if q.mnemonic in('ret','jmp','int3'): break
