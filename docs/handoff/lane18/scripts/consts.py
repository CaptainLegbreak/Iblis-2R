"""consts.py VA..: rip-relative data an SSE function reads: address, 16 bytes as ints and floats"""
import sys,struct; sys.path.insert(0,'/home/claude/iblis-2r/tools'); import common,capstone
pe=common.Image('/home/claude/image/d2r95032.pe'); md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64); md.detail=True
for v in sys.argv[1:]:
    a=int(v,16); sz=common.functions()['0x%016X'%a]['size']; print('==',v)
    for x in md.disasm(pe.read(a-0x140000000,sz),a):
        for o in x.operands:
            if o.type==capstone.x86.X86_OP_MEM and o.mem.base==capstone.x86.X86_REG_RIP:
                t=x.address+x.size+o.mem.disp; b=pe.read(t-0x140000000,16)
                print('%3x %-9s %X %s %s'%(x.address-a,x.mnemonic,t,' '.join('%08X'%i for i in struct.unpack('<4I',b)),' '.join('%.9g'%f for f in struct.unpack('<4f',b))))
