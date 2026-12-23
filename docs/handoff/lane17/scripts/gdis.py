import sys,re
exec(open('/home/user/s/sites.py').read().split("t=int(sys.argv[1]")[0])
sys.path.insert(0,'/home/claude/iblis-2r/tools')
import os; os.chdir('/home/claude/iblis-2r')
from common import *
FN=functions(); v=int(sys.argv[1],16); size=FN['0x%016X'%v]['size']
for i in md.disasm(d[off(v):off(v)+size],v): print(hex(i.address-v)[2:].rjust(4),i.mnemonic,i.op_str)
