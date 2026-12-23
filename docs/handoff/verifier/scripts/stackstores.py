# For callee:idx (stack args), scan every caller in full for writes overlapping the outgoing slot at call-time rsp.
import sys, os, json
sys.path.insert(0, os.path.join(sys.argv[1], 'tools')); os.chdir(sys.argv[1])
from common import *
import capstone
from capstone import x86
img = Image(settings()['image']); F = {int(r[0], 16): r[1] for r in json.load(open('build/functions.json'))['functions']}
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64); md.detail = True
callee = int(sys.argv[2], 16); idxs = [int(x) for x in sys.argv[3:]]
for f in sorted(F):
    code = img.read(f - 0x140000000, F[f])
    hits = [f+o for o in range(len(code)-4) if code[o] in (0xe8, 0xe9) and (f+o+5+int.from_bytes(code[o+1:o+5],'little',signed=True))&0xffffffffffffffff==callee]
    if not hits: continue
    ins = list(md.disasm(code, f)); delta = 0; D = {}; notes = set(); RB = {}; rbp = None; r11 = None
    for i in ins:
        D[i.address] = delta; RB[i.address] = (rbp, r11)
        if i.mnemonic == 'mov' and i.operands[0].type == x86.X86_OP_REG and i.operands[0].reg == x86.X86_REG_R11 and i.operands[1].type == x86.X86_OP_REG and i.operands[1].reg == x86.X86_REG_RSP: r11 = -delta
        elif i.operands and i.operands[0].type == x86.X86_OP_REG and i.operands[0].reg in (x86.X86_REG_R11, x86.X86_REG_R11D) and i.mnemonic != 'push' and i.operands[0].access & capstone.CS_AC_WRITE: r11 = None
        if i.operands and i.operands[0].type == x86.X86_OP_REG and i.operands[0].reg in (x86.X86_REG_RBP, x86.X86_REG_EBP) and (i.operands[0].access & capstone.CS_AC_WRITE) and i.mnemonic not in ('push',):
            if i.mnemonic == 'lea' and i.operands[1].mem.base == x86.X86_REG_RSP and i.operands[1].mem.index == 0: rbp = -delta + i.operands[1].mem.disp
            elif i.mnemonic == 'lea' and i.operands[1].mem.base == x86.X86_REG_R11 and i.operands[1].mem.index == 0 and r11 is not None: rbp = r11 + i.operands[1].mem.disp
            elif i.mnemonic == 'mov' and i.operands[1].type == x86.X86_OP_REG and i.operands[1].reg == x86.X86_REG_RSP: rbp = -delta
            else: rbp = None
        if i.mnemonic == 'push': delta += 8
        elif i.mnemonic == 'pop': delta -= 8
        elif i.mnemonic in ('sub', 'add') and i.operands[0].type == x86.X86_OP_REG and i.operands[0].reg == x86.X86_REG_RSP:
            if i.operands[1].type == x86.X86_OP_IMM: delta += i.operands[1].imm * (1 if i.mnemonic == 'sub' else -1)
            else: notes.add('dynamic rsp change %x' % i.address)
        if any(o.type == x86.X86_OP_REG and o.reg == x86.X86_REG_RBP for o in i.operands) and i.mnemonic in ('lea','mov') and i.operands[0].type == x86.X86_OP_REG and i.operands[0].reg == x86.X86_REG_RBP:
            notes.add('rbp set %x: %s %s' % (i.address, i.mnemonic, i.op_str))
    for h in hits:
        if h not in D: print(hex(f), 'site %x not on instruction boundary' % h); continue
        dc = D[h]; bad = []
        for i in ins:
            for o in i.operands:
                if o.type == x86.X86_OP_MEM and (o.access & capstone.CS_AC_WRITE) and o.mem.base in (x86.X86_REG_RSP, x86.X86_REG_RBP):
                    if o.mem.base == x86.X86_REG_RBP:
                        rb = RB[i.address][0]
                        if rb is None: continue  # rbp not a frame pointer here: object write
                        rel = rb + o.mem.disp + dc
                    else:
                        rel = o.mem.disp + dc - D[i.address]
                    if o.mem.index != 0: bad.append('indexed base=%#x %x %s %s' % (rel, i.address, i.mnemonic, i.op_str)); continue
                    for p in idxs:
                        lo = 0x20 + 8 * (p - 4)
                        if rel < lo + 8 and rel + o.size > lo:
                            bad.append('idx%d %x %s %s' % (p, i.address, i.mnemonic, i.op_str))
            if i.mnemonic in ('lea',) and i.operands[1].mem.base in (x86.X86_REG_RSP, x86.X86_REG_RBP):
                if i.operands[1].mem.base == x86.X86_REG_RSP: rel = i.operands[1].mem.disp + dc - D[i.address]
                elif RB[i.address][0] is not None: rel = RB[i.address][0] + i.operands[1].mem.disp + dc
                else: continue
                if 0x20 <= rel <= 0x20 + 8 * (max(idxs) - 4): bad.append('lea-into-arg-area %x %s %s' % (i.address, i.mnemonic, i.op_str))
        print(hex(f), 'site %x' % h, 'clean' if not bad else bad[:6], sorted(notes)[:3])
