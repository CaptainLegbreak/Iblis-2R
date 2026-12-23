# fd.py START [LEN|END] : disassemble a function (size from functions.json)
import sys,json
sys.path.insert(0,'/tmp/boardrepo/tools')
from common import *
import capstone
img=Image(settings()['image']); F={int(r[0],16):r[1] for r in json.load(open('/tmp/boardrepo/build/functions.json'))['functions']}
v=int(sys.argv[1],16); n=int(sys.argv[2],0) if len(sys.argv)>2 else F.get(v,0x80)
for i in capstone.Cs(3,8).disasm(img.read(v-0x140000000,n),v): print('%x: %s %s'%(i.address,i.mnemonic,i.op_str))
