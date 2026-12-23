import sys, os, json
sys.path.insert(0, os.path.join(sys.argv[1], 'tools')); os.chdir(sys.argv[1])
from common import *
import capstone
img = Image(settings()['image']); F = {int(r[0], 16): r[1] for r in json.load(open('build/functions.json'))['functions']}
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
v = int(sys.argv[2], 16)
print(hex(v), F[v])
for i in md.disasm(img.read(v - 0x140000000, F[v]), v):
    print('%x  %s %s' % (i.address, i.mnemonic, i.op_str))
