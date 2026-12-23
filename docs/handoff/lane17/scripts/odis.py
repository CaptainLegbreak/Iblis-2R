"""odis.py VA: offsets and instructions of the target in work/VA/candidate.obj"""
import sys; sys.path.insert(0,'/home/claude/iblis-2r/tools')
import capstone
from common import *
O=Obj('/home/claude/iblis-2r/work/%s/candidate.obj'%sys.argv[1])
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64)
s=[f for f in O.functions() if f['name'].startswith('?sub_') and sys.argv[1] in f['name'].split('@')[0]][0]
d=O.sections[s['sec']-1]['data'][s['value']:]
for i in md.disasm(d,0): print(hex(i.address)[2:].rjust(4),i.mnemonic,i.op_str)
