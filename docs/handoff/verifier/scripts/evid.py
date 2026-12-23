# evid.py ROOT CALLEE REGS N : per site, the backward path search's last writes and distance; prints the code from the last write (max 14 instructions) to the call.
import sys, os, json
sys.path.insert(0, os.path.join(sys.argv[1], 'tools')); os.chdir(sys.argv[1])
from common import *
import capstone, collections
from capstone import x86
img = Image(settings()['image']); F = {int(r[0], 16): r[1] for r in json.load(open('build/functions.json'))['functions']}
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64); md.detail = True
callee = int(sys.argv[2], 16); regs = set(sys.argv[3].split(',')); cnt = collections.Counter(); out = []
for f in sorted(F):
    code = img.read(f - 0x140000000, F[f])
    hits = [f+o for o in range(len(code)-4) if code[o] in (0xe8, 0xe9) and (f+o+5+int.from_bytes(code[o+1:o+5],'little',signed=True))&0xffffffffffffffff==callee]
    if not hits: continue
    ins = list(md.disasm(code, f)); idx = {i.address: n for n, i in enumerate(ins)}; preds = collections.defaultdict(list)
    for n, i in enumerate(ins):
        if i.mnemonic.startswith('j') and i.operands and i.operands[0].type == x86.X86_OP_IMM and i.operands[0].imm in idx: preds[idx[i.operands[0].imm]].append(n)
        if i.mnemonic not in ('jmp', 'ret', 'int3') and n + 1 < len(ins): preds[n + 1].append(n)
    for h in hits:
        if h not in idx: cnt['off linear'] += 1; continue
        d = {idx[h]: 0}; q = collections.deque([idx[h]]); w = {}; call = False; ent = False
        while q:
            n = q.popleft()
            if n == 0: ent = True
            for p in preds[n]:
                if p in d: continue
                d[p] = d[n] + 1; i = ins[p]
                if i.mnemonic == 'call': call = True; continue
                if {i.reg_name(x) for x in i.regs_access()[1]} & regs: w[p] = d[p]; continue
                q.append(p)
        if not w: cnt['no write: entry only' if ent and not call else 'no write: previous call only' if call and not ent else 'no write: both'] += 1; continue
        near = min(w.values()); ptr = any(ins[p].mnemonic == 'lea' or (ins[p].mnemonic == 'mov' and ins[p].op_str.split(',')[0] in ('rcx', 'rdx')) for p in w)
        cnt['write'] += 1; cnt['write near' if near <= 10 else 'write far'] += 1; cnt['write ptr'] += ptr
        out.append((f, h, sorted((v, '%x: %s %s' % (ins[p].address, ins[p].mnemonic, ins[p].op_str)) for p, v in w.items()), near <= 10 or ptr, [ins[k] for k in range(max(0, idx[h] - min(near, 14)), idx[h] + 1)]))
print(dict(cnt))
for f, h, w, look, c in out:
    print('%s %x site %x' % ('READ' if look else 'far ', f, h), w)
    if look:
        for i in c: print('       %x %s %s' % (i.address, i.mnemonic, i.op_str))
