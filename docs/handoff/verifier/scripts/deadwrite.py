# For callee and one register family: each last write reaching a call site, and the reads of it between the write and the site (on any path).
# A write nobody reads before the call is a SET (fails the entry). Sites off the linear disassembly are resynchronised a few bytes back and printed.
import sys, os, json
sys.path.insert(0, os.path.join(sys.argv[1], 'tools')); os.chdir(sys.argv[1])
from common import *
import capstone
from capstone import x86
img = Image(settings()['image']); F = {int(r[0], 16): r[1] for r in json.load(open('build/functions.json'))['functions']}
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64); md.detail = True
callee = int(sys.argv[2], 16); regs = set(sys.argv[3].split(','))
def rw(i):
    r, w = i.regs_access(); r = {i.reg_name(x) for x in r}; w = {i.reg_name(x) for x in w}
    if i.mnemonic in ('xor', 'xorps', 'pxor', 'sub') and len(i.operands) == 2 and len(set(x.strip() for x in i.op_str.split(','))) == 1: r = set()
    return bool(r & regs), bool(w & regs)
n_ok = 0
for f in sorted(F):
    code = img.read(f - 0x140000000, F[f])
    hits = [f+o for o in range(len(code)-4) if code[o] in (0xe8, 0xe9) and (f+o+5+int.from_bytes(code[o+1:o+5],'little',signed=True))&0xffffffffffffffff==callee]
    if not hits: continue
    ins = list(md.disasm(code, f)); idx = {i.address: n for n, i in enumerate(ins)}
    preds = {n: [] for n in range(len(ins))}; jt = any(i.mnemonic == 'jmp' and i.operands[0].type != x86.X86_OP_IMM for i in ins)
    for n, i in enumerate(ins):
        if i.mnemonic.startswith('j') and i.operands and i.operands[0].type == x86.X86_OP_IMM:
            t = idx.get(i.operands[0].imm)
            if t is not None: preds[t].append(n)
        if i.mnemonic not in ('jmp', 'ret', 'int3') and n + 1 < len(ins): preds[n + 1].append(n)
    for h in hits:
        if h not in idx:
            for back in range(60, 4, -1):
                w = list(md.disasm(img.read(h - back - 0x140000000, back + 5), h - back))
                if w and w[-1].address == h: break
            print('%x site %x OFF THE LINEAR DISASSEMBLY:' % (f, h)); [print('     %x %s %s' % (i.address, i.mnemonic, i.op_str)) for i in w[-9:]]; continue
        # walk back; state = has the register been read later on this path?
        seen = set(); st = [(idx[h], False)]; bad = []; open_ = False
        while st:
            n, rd = st.pop()
            if not preds[n] and n != 0 and jt: open_ = True
            for p in preds[n]:
                i = ins[p]
                if i.mnemonic == 'call': continue
                r, w = rw(i)
                if w:
                    if not rd: bad.append('%x: %s %s' % (i.address, i.mnemonic, i.op_str))
                    continue
                s = (p, rd or r)
                if s not in seen: seen.add(s); st.append(s)
        if bad: print('%x site %x UNREAD WRITE:' % (f, h), sorted(set(bad)))
        elif open_: print('%x site %x ok, but a path comes from a jump table (not followed)' % (f, h))
        else: n_ok += 1
print(hex(callee), 'sites with no unread write:', n_ok)
