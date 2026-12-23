# sites_ctx.py CALLEE N : the last N instructions before each call site (linear, from the caller's start)
import sys, json, struct; sys.path.insert(0,'/tmp/boardrepo/tools')
from common import *
import capstone
img=Image(settings()['image']); md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64); F={int(r[0],16):r[1] for r in json.load(open('/tmp/boardrepo/build/functions.json'))['functions']}
c=int(sys.argv[1],16); n=int(sys.argv[2]); S=[int(x,16) for x in sys.argv[3:]]
for s in S:
    f=max(a for a in F if a<=s); l=[i for i in md.disasm(img.read(f-BASE,s+5-f),f)]; print('-- in %x'%f)
    for i in l[-n:]: print('  %x %s %s'%(i.address,i.mnemonic,i.op_str))
