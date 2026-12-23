# For callee:reglist, walk every path backwards from each call site (via a CFG of the caller) until a call or entry;
# report the last writes of any listed register reached on some path (and whether entry is reached = forwarded).
import sys, os, json
sys.path.insert(0, os.path.join(sys.argv[1], 'tools')); os.chdir(sys.argv[1])
from common import *
import capstone
from capstone import x86
img = Image(settings()['image']); F = {int(r[0], 16): r[1] for r in json.load(open('build/functions.json'))['functions']}
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64); md.detail = True
callee = int(sys.argv[2], 16); regs = set(sys.argv[3].split(','))
for f in sorted(F):
    code = img.read(f - 0x140000000, F[f])
    hits = [f+o for o in range(len(code)-4) if code[o] in (0xe8, 0xe9) and (f+o+5+int.from_bytes(code[o+1:o+5],'little',signed=True))&0xffffffffffffffff==callee]
    if not hits: continue
    ins = list(md.disasm(code, f)); idx = {i.address: n for n, i in enumerate(ins)}
    preds = {n: [] for n in range(len(ins))}
    for n, i in enumerate(ins):
        tgt = None
        if i.mnemonic.startswith('j') and i.operands and i.operands[0].type == x86.X86_OP_IMM:
            tgt = idx.get(i.operands[0].imm)
            if tgt is not None: preds[tgt].append(n)
        if i.mnemonic not in ('jmp', 'ret') and not i.mnemonic.startswith('int3') and n + 1 < len(ins):
            preds[n + 1].append(n)
    for h in hits:
        if h not in idx:
            print(hex(f), 'site %x NOT ON AN INSTRUCTION BOUNDARY: read it by hand' % h); continue
        k = idx[h]; seen = set(); stack = [k]; found = set(); entry = False; stopcall = 0
        while stack:
            n = stack.pop()
            for p in preds[n]:
                if p in seen: continue
                seen.add(p); i = ins[p]
                if i.mnemonic == 'call': stopcall += 1; continue
                _, w = i.regs_access()
                if {i.reg_name(x) for x in w} & regs:
                    found.add('%x: %s %s' % (i.address, i.mnemonic, i.op_str)); continue
                stack.append(p)
            if not preds[n] and n == 0: entry = True
        if 0 in seen or k == 0: entry = entry or True if 0 in seen and not any(ins[0].address == int(x.split(':')[0],16) for x in found) else entry
        print(hex(f), 'site %x' % h, 'writes:', sorted(found) or '-', '| reaches entry' if (0 in seen or k == 0) else '')
