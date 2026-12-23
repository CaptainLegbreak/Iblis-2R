import sys, os
sys.path.insert(0, os.path.join(sys.argv[1], 'tools')); os.chdir(sys.argv[1])
from common import *
import capstone, json
img = Image(settings()['image'])
F = {int(r[0],16): r[1] for r in json.load(open('build/functions.json'))['functions']}
callee = int(sys.argv[2],16); callers = [int(x,16) for x in sys.argv[3:]]
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
for c in callers:
    code = img.read(c - 0x140000000, F[c])
    ins = list(md.disasm(code, c))
    for k, i in enumerate(ins):
        if i.mnemonic == 'call' and i.op_str == hex(callee):
            for j in ins[max(0,k-14):k+1]: print(hex(j.address), j.mnemonic, j.op_str)
            print('--')
