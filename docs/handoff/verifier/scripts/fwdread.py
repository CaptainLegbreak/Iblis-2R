# Callee entry dataflow: on any path from entry, is a register family read (or a call/jmp-out reached) before written?
import sys, os, json
sys.path.insert(0, os.path.join(sys.argv[1], 'tools')); os.chdir(sys.argv[1])
from common import *
import capstone
from capstone import x86
img = Image(settings()['image']); F = {int(r[0], 16): r[1] for r in json.load(open('build/functions.json'))['functions']}
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64); md.detail = True
v = int(sys.argv[2], 16); fam = set(sys.argv[3].split(','))
ins = list(md.disasm(img.read(v - 0x140000000, F[v]), v)); idx = {i.address: n for n, i in enumerate(ins)}
def succ(n):
    i = ins[n]; out = []
    if i.mnemonic.startswith('j') and i.operands and i.operands[0].type == x86.X86_OP_IMM:
        t = idx.get(i.operands[0].imm)
        out.append(t if t is not None else ('out', i.operands[0].imm))
    if i.mnemonic not in ('jmp', 'ret', 'int3') and n + 1 < len(ins): out.append(n + 1)
    return out
seen = set(); stack = [0]; reads = set(); calls = set(); outs = set()
while stack:
    n = stack.pop()
    if n in seen: continue
    seen.add(n); i = ins[n]
    r, w = i.regs_access(); r = {i.reg_name(x) for x in r}; w = {i.reg_name(x) for x in w}
    if i.mnemonic == 'call':
        calls.add('%x: call %s' % (i.address, i.op_str)); continue      # rcx (volatile) passed to that call
    if r & fam and not (i.mnemonic == 'xor' and len(i.operands) == 2 and i.op_str.split(',')[0].strip() == i.op_str.split(',')[1].strip()):
        reads.add('%x: %s %s' % (i.address, i.mnemonic, i.op_str)); continue
    if w & fam: continue
    for s in succ(n):
        if isinstance(s, tuple): outs.add('%x: %s -> %x (tail)' % (i.address, i.mnemonic, s[1]))
        else: stack.append(s)
    if i.mnemonic == 'ret': outs.add('%x: ret' % i.address)
print(hex(v), sorted(fam)[:2], 'reads before write:', sorted(reads) or '-', '| calls reached first:', sorted(calls) or '-', '| exits:', sorted(outs))
