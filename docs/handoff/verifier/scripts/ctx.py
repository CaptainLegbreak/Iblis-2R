import sys, os, json
sys.path.insert(0, os.path.join(sys.argv[1], 'tools')); os.chdir(sys.argv[1])
from common import *
import capstone
img = Image(settings()['image']); F = {int(r[0], 16): r[1] for r in json.load(open('build/functions.json'))['functions']}
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
callee = int(sys.argv[2], 16); n = int(sys.argv[3])
for f in sorted(F):
    code = img.read(f - 0x140000000, F[f])
    hits = [f+o for o in range(len(code)-4) if code[o] in (0xe8, 0xe9) and (f+o+5+int.from_bytes(code[o+1:o+5],'little',signed=True))&0xffffffffffffffff==callee]
    if not hits: continue
    ins = list(md.disasm(code, f))
    for h in hits:
        k = next(n2 for n2, i in enumerate(ins) if i.address == h)
        print('== caller %x size %d site %x' % (f, F[f], h))
        for i in ins[max(0, k-n):k+2]: print('  %x  %s %s' % (i.address, i.mnemonic, i.op_str))
