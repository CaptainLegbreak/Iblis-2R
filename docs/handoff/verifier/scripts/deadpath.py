# deadpath.py ROOT CALLEE regs SITE : for each write nobody reads before SITE on some path, one such path (jumps and register uses only) and every read of that write elsewhere
import sys, os, json
sys.path.insert(0, os.path.join(sys.argv[1], 'tools')); os.chdir(sys.argv[1])
from common import *
import capstone
from capstone import x86
img = Image(settings()['image']); F = {int(r[0], 16): r[1] for r in json.load(open('build/functions.json'))['functions']}
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64); md.detail = True
regs = set(sys.argv[3].split(',')); h = int(sys.argv[4], 16); f = max(a for a in F if a <= h)
def rw(i):
    r, w = i.regs_access(); r = {i.reg_name(x) for x in r}; w = {i.reg_name(x) for x in w}
    if i.mnemonic in ('xor', 'xorps', 'pxor', 'sub') and len(i.operands) == 2 and len(set(x.strip() for x in i.op_str.split(','))) == 1: r = set()
    return bool(r & regs), bool(w & regs)
ins = list(md.disasm(img.read(f - 0x140000000, F[f]), f)); idx = {i.address: n for n, i in enumerate(ins)}
preds = {n: [] for n in range(len(ins))}; succ = {n: [] for n in range(len(ins))}
for n, i in enumerate(ins):
    if i.mnemonic.startswith('j') and i.operands and i.operands[0].type == x86.X86_OP_IMM:
        t = idx.get(i.operands[0].imm)
        if t is not None: preds[t].append(n); succ[n].append(t)
    if i.mnemonic not in ('jmp', 'ret', 'int3') and n + 1 < len(ins): preds[n + 1].append(n); succ[n].append(n + 1)
st = [idx[h]]; par = {idx[h]: None}; bad = []
while st:
    n = st.pop(0)
    for p in preds[n]:
        if p in par: continue
        i = ins[p]
        if i.mnemonic == 'call': continue
        r, w = rw(i)
        if w: bad.append((p, n)); continue
        if r: continue
        par[p] = n; st.append(p)
fmt = lambda i: '%x %s %s' % (i.address, i.mnemonic, i.op_str)
for p, n in sorted(set(bad)):
    print('WRITE', fmt(ins[p])); path = []
    while n is not None:
        i = ins[n]
        if i.mnemonic[0] == 'j' or i.address == h: path.append(fmt(i))
        n = par[n]
    print('   path:', ' ; '.join(path)[:420])
    s = [(p, x) for x in succ[p]]; seen = set(); rd = []; ends = set(); s = list(succ[p])
    while s:
        x = s.pop()
        if x in seen: continue
        seen.add(x); i = ins[x]; r, w = rw(i)
        if i.mnemonic == 'call': ends.add(fmt(i)); continue
        if r: rd.append(fmt(i))
        if w: continue
        s += succ[x]
    print('   read at:', rd[:6], '| calls reached:', sorted(ends)[:7])
