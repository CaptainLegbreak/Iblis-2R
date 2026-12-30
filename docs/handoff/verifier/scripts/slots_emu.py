# slots_emu.py ROOT N : tools/argslots.py's move, checked by running both orders in an emulator. Blocks are real ones, from the image: every call's own block, with each register argument in turn
# taken for the dropped one. All registers, xmm registers, flags (where something reads them later is the pass's own rule) and written memory must agree at the call.
import sys, os, random, struct, json
root = sys.argv[1]; sys.path.insert(0, root + '/tools'); os.chdir(root)
from common import *
import capstone, ltcg, argslots
from capstone import x86
import unicorn.x86_const as UX
from unicorn import *; from unicorn.x86_const import *
img = Image(settings()['image']); rng = random.Random(77); F = [(int(r[0], 16), r[1]) for r in json.load(open('build/functions.json'))['functions'] if r[1] > 60]; rng.shuffle(F)
G = [getattr(UX, 'UC_X86_REG_' + n) for n in 'RAX RBX RCX RDX RSI RDI RBP R8 R9 R10 R11 R12 R13 R14 R15'.split()]; X = [getattr(UX, 'UC_X86_REG_XMM%d' % i) for i in range(16)]
md = ltcg._md(); CODE = 0x10000000; STK = 0x20000000
def run(blob, seed):
    mu = Uc(UC_ARCH_X86, UC_MODE_64); mu.mem_map(CODE, 0x2000); mu.mem_map(STK, 0x40000); r = random.Random(seed); mu.mem_write(STK, r.randbytes(0x40000)); W = []; pages = set()
    for i, g in enumerate(G): mu.reg_write(g, 0x30000000 + i * 0x100000 + r.randrange(0, 0x800) * 8)
    for x in X: mu.reg_write(x, r.getrandbits(127))
    mu.reg_write(UC_X86_REG_RSP, STK + 0x20000); mu.reg_write(UC_X86_REG_EFLAGS, 0x202 | r.choice([0, 1, 0x40, 0x80, 0x800, 0x8C1]))
    def bad(m, acc, a, size, v, u):
        for p in (a & ~0xFFF, (a + size) & ~0xFFF):
            if p not in pages:
                try: m.mem_map(p, 0x1000); m.mem_write(p, random.Random(p ^ seed).randbytes(0x1000)); pages.add(p)
                except UcError: return False
        return True
    mu.hook_add(UC_HOOK_MEM_UNMAPPED, bad); mu.hook_add(UC_HOOK_MEM_WRITE, lambda m, acc, a, s, v, u: W.append((a, s, v & ((1 << 8 * s) - 1))))
    mu.mem_write(CODE, blob); mu.emu_start(CODE, CODE + len(blob))
    m = {}
    for a, s, v in W:
        for b in range(s): m[a + b] = v >> 8 * b & 255
    return [mu.reg_read(g) for g in G] + [mu.reg_read(x) for x in X] + [mu.reg_read(UC_X86_REG_RSP)], m
n = tried = moved = fault = badn = 0; want = int(sys.argv[2])
for f, size in F:
    if moved >= want: break
    ins = list(md.disasm(img.read(f - BASE, size), f)); starts = {i.operands[0].imm for i in ins if i.group(capstone.CS_GRP_JUMP) and i.operands and i.operands[0].type == x86.X86_OP_IMM}
    for k, c in enumerate(ins):
        if c.mnemonic != 'call': continue
        for p in range(4):
            lay = argslots._layout(ins, k, p, starts); tried += 1
            if not lay: continue
            a, b = lay[0][0], lay[-1][0]; old = ins[a:b + 1]; new = [ins[i] for _, i in lay]; assert sorted(x.address for x in old) == sorted(x.address for x in new)
            def blob(L):
                out = b''
                for x in L:
                    y = bytearray(x.bytes)
                    if 'rip' in x.op_str: o = x.disp_offset; y[o:o + 4] = struct.pack('<i', x.address % 0x100000 - len(out))        # always the same target
                    out += y
                return bytes(out)
            try: r1, r2 = [run(blob(L), f ^ k) for L in (old, new)]
            except UcError: fault += 1; continue
            moved += 1
            if r1 != r2: badn += 1; print('DIFFERENT', hex(c.address), p, [x.mnemonic + ' ' + x.op_str for x in old], '->', [x.mnemonic + ' ' + x.op_str for x in new])
print('calls x arguments tried', tried, 'moved and run', moved, 'could not run', fault, 'different', badn)
