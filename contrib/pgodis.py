# usage (repo root): python3 contrib/pgodis.py work/<VA>/candidate.obj 0x<VA>
# Our compiled function (after match.py's PGO normalisation, when it applies) side by side with the image, one
# instruction per line, '*' where they differ. Reads the image path from ~/.iblis-2r.json. Prints disassembly:
# never commit or paste its output into the repo.
import sys, os; sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'tools'))
from common import Obj, settings
import pgo, capstone
o = Obj(sys.argv[1]); va = int(sys.argv[2], 16)
from common import markers, va_key, undecorate_base
src = os.path.splitext(sys.argv[1])[0] + '.cpp'
defs, _ = markers(src)
target = [k for k, v in defs.items() if va_key(v) == va_key(sys.argv[2])][0]
f = [s for s in o.functions() if undecorate_base(s['name']) == target] or \
    [s for s in o.functions() if undecorate_base(s['name']).split('::')[-1] == target.split('::')[-1]]
f = f[0]
if pgo.interesting(o, f):
    o2, notes = pgo.normalise(o, f); o = o2; f = o.symbols[f['idx']]
sec, a, b = o.extent(f)
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
ours = ['%-7s %s' % (i.mnemonic, i.op_str) for i in md.disasm(sec['data'][a:b], 0)]
img = settings()['image']
import struct
d = open(img, 'rb').read()
pe = struct.unpack_from('<I', d, 0x3c)[0]; nsec = struct.unpack_from('<H', d, pe + 6)[0]; opt = struct.unpack_from('<H', d, pe + 20)[0]
rva = va - 0x140000000
for i in range(nsec):
    so = pe + 24 + opt + 40 * i
    vs, vaddr, rs, rp = struct.unpack_from('<IIII', d, so + 8)
    if vaddr <= rva < vaddr + vs: off = rp + rva - vaddr
orig = ['%-7s %s' % (i.mnemonic, i.op_str) for i in md.disasm(d[off:off + (b - a) + 64], 0)][:len(ours) + 5]
for k in range(max(len(ours), len(orig))):
    x = ours[k] if k < len(ours) else ''; y = orig[k] if k < len(orig) else ''
    print('%s %-45s | %s' % (' ' if x == y else '*', x, y))
