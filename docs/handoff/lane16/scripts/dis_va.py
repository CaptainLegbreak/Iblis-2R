import sys, struct
from capstone import Cs, CS_ARCH_X86, CS_MODE_64
data=open(sys.argv[1],'rb').read(); va=int(sys.argv[2],16); n=int(sys.argv[3]) if len(sys.argv)>3 else 60
pe=struct.unpack_from('<I',data,0x3c)[0];nsec=struct.unpack_from('<H',data,pe+6)[0];opt=struct.unpack_from('<H',data,pe+20)[0]
secs=[struct.unpack_from('<IIII',data,pe+24+opt+40*i+8) for i in range(nsec)]
def off(rva):
    for vs,sva,rs,ro in secs:
        if sva<=rva<sva+vs: return ro+rva-sva
o=off(va-0x140000000)
for k,i in enumerate(Cs(CS_ARCH_X86,CS_MODE_64).disasm(data[o:o+n*8],va)):
    print('%X  %s %s'%(i.address,i.mnemonic,i.op_str))
    if k>=n: break
