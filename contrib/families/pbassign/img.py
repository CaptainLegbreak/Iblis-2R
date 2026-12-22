import os,sys,struct,re,json,capstone
sys.path.insert(0,os.path.join(os.path.dirname(os.path.abspath(__file__)),'..','..','..','tools'))
from common import settings
_i=open(settings()['image'],'rb').read()
_pe=struct.unpack_from('<I',_i,0x3c)[0]; _n=struct.unpack_from('<H',_i,_pe+6)[0]; _o=struct.unpack_from('<H',_i,_pe+20)[0]
secs=[struct.unpack_from('<8sIIII',_i,_pe+24+_o+k*40) for k in range(_n)]
def rd(va,n):
    rva=va-0x140000000
    for q in secs:
        if q[2]<=rva<q[2]+max(q[1],q[3]): o=rva-q[2]+q[4]; return _i[o:o+n]
    return b''
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64)
def dis(va,n): return list(md.disasm(rd(va,n),va))
def q(va): return struct.unpack('<Q',rd(va,8))[0]
