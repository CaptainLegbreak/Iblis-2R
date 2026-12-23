import sys; sys.path.insert(0,'/home/claude/iblis-2r/tools'); import common,capstone
pe=common.Image('/home/claude/image/d2r95032.pe'); md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64)
for v in sys.argv[1:]:
    a=int(v,16); sz=common.functions()['0x%016X'%a]['size']
    print('==',v,sz)
    for x in md.disasm(pe.read(a-0x140000000,sz),a): print('%x %s %s'%(x.address-a,x.mnemonic,x.op_str))
