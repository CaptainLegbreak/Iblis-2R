# For each callee: does it save an argument register to its home slot at entry, and read that slot back later?
import sys, os, json
sys.path.insert(0, os.path.join(sys.argv[1], 'tools')); os.chdir(sys.argv[1])
from common import *
import capstone
from capstone import x86
img = Image(settings()['image']); F = {int(r[0], 16): r[1] for r in json.load(open('build/functions.json'))['functions']}
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64); md.detail = True
HOME = {0: (x86.X86_REG_RCX, 8), 1: (x86.X86_REG_RDX, 0x10), 2: (x86.X86_REG_R8, 0x18), 3: (x86.X86_REG_R9, 0x20)}
for spec in sys.argv[2:]:
    v, p = spec.split(':'); v = int(v, 16); p = int(p)
    reg, slot = HOME[p]
    ins = list(md.disasm(img.read(v - 0x140000000, F[v]), v))
    saved = None; frame = 0; k = 0
    for k, i in enumerate(ins[:12]):
        if i.mnemonic == 'mov' and i.operands[0].type == x86.X86_OP_MEM and i.operands[0].mem.base == x86.X86_REG_RSP \
                and i.operands[1].type == x86.X86_OP_REG and i.operands[1].reg in (reg,) :
            saved = i.operands[0].mem.disp + frame
        elif i.mnemonic == 'push':
            frame += 8
        elif i.mnemonic == 'sub' and i.operands[0].reg == x86.X86_REG_RSP:
            frame += i.operands[1].imm; break
    reads = []
    if saved == slot:
        for i in ins:
            for o in i.operands:
                if o.type == x86.X86_OP_MEM and o.mem.base == x86.X86_REG_RSP and o.mem.disp == slot + frame and (o.access & capstone.CS_AC_READ) and not (o.access & capstone.CS_AC_WRITE):
                    reads.append(hex(i.address) + ' ' + i.mnemonic + ' ' + i.op_str)
    print(hex(v), 'idx', p, 'home-saved' if saved == slot else 'not saved', 'reads back:', reads[:4])
