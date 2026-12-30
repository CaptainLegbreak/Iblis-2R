# argcheck.py VA:idx ... : is argument idx (0 rcx, 1 rdx, 2 r8, 3 r9, 4.. stack) of VA one that the link dropped? Written new on 2026-12-30 by 2r-vf30, independent of argsum.sh.
# Callee: the incoming value is followed on every path (registers, copies, home slot); a use of it is a READ, handing it on is a PASS that is followed into the next callee.
# Sites: every direct call and tail jump in the image, and whether anything reaching it sets the register or slot. Pointers to the callee are listed too.
import sys, re, json, struct, bisect, pickle, os
sys.path.insert(0, '/tmp/boardrepo/tools')
from common import *
import capstone
from capstone import x86
from capstone.x86 import *
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64); md.detail = True
img = Image(settings()['image']); FL = sorted((int(r[0], 16), r[1]) for r in json.load(open('/tmp/boardrepo/build/functions.json'))['functions']); FS = dict(FL); VS = [a for a, _ in FL]
FAM = {}
for g in ('rax eax ax al ah', 'rbx ebx bx bl bh', 'rcx ecx cx cl ch', 'rdx edx dx dl dh', 'rsi esi si sil', 'rdi edi di dil', 'rbp ebp bp bpl', 'rsp esp sp spl') + tuple('r%d r%dd r%dw r%db' % (n, n, n, n) for n in range(8, 16)):
    for n in g.split(): FAM[n] = g.split()[0]
ARG = ['rcx', 'rdx', 'r8', 'r9']; VOL = {'rax', 'rcx', 'rdx', 'r8', 'r9', 'r10', 'r11'}
RP = '/home/claude/refs.pkl'
def own(a):
    i = bisect.bisect_right(VS, a) - 1; return VS[i] if a < VS[i] + VS and False else (VS[i] if a < VS[i] + FS[VS[i]] else None)
if not os.path.exists(RP):
    C, P = {}, {}; S = set(VS)
    for f, n in FL:
        c = img.read(f - BASE, n)
        for k in range(len(c) - 4):
            if c[k] in (0xE8, 0xE9) or (c[k] & 0xF0 == 0x80 and k and c[k - 1] == 0x0F):
                t = f + k + 5 + struct.unpack_from('<i', c, k + 1)[0]
                if t in S and not (f <= t < f + n and c[k] != 0xE8): C.setdefault(t, []).append((f, f + k, c[k]))
            if c[k] == 0x05 or c[k] & 0xC7 == 0x05:
                t = f + k + 5 + struct.unpack_from('<i', c, k + 1)[0]
                if t in S and k >= 2 and c[k - 1] in (0x8D,): P.setdefault(t, []).append('lea %x' % (f + k))
    for name, va, vsz, rp, rs in img.secs:
        if name == '.text': continue
        d = img.d[rp:rp + min(rs, vsz)]
        for k in range(0, len(d) - 7, 8):
            t = struct.unpack_from('<Q', d, k)[0]
            if t in S: P.setdefault(t, []).append('ptr %x in %s' % (BASE + va + k, name))
    pickle.dump((C, P), open(RP, 'wb'))
CALLS, PTRS = pickle.load(open(RP, 'rb')); _I = {}
def own(a):
    i = bisect.bisect_right(VS, a) - 1; return VS[i] if a < VS[i] + FS[VS[i]] else None
class Fn: pass
def load(v):
    if v in _I: return _I[v]
    f = Fn(); f.v = v; code = img.read(v - BASE, FS[v]); f.ins = list(md.disasm(code, v)); f.at = {i.address: k for k, i in enumerate(f.ins)}; n = len(f.ins); f.succ = [[] for _ in f.ins]
    tgt = set(); ind = []
    for k, i in enumerate(f.ins):
        m = i.mnemonic
        if m == 'jmp' or m.startswith('j') or m.startswith('loop'):
            if i.operands and i.operands[0].type == X86_OP_IMM:
                t = i.operands[0].imm
                if t in f.at: f.succ[k].append(f.at[t]); tgt.add(f.at[t])
            else: ind.append(k)
            if m != 'jmp' and k + 1 < n: f.succ[k].append(k + 1)
        elif m in ('ret', 'int3', 'ud2', 'hlt') or m.startswith('ret'): pass
        elif k + 1 < n: f.succ[k].append(k + 1)
    if ind:       # jump tables: rva entries behind the code of this function that point into it
        T = set()
        for o in range(0, len(code) - 3):
            r = struct.unpack_from('<I', code, o)[0] + BASE
            if v <= r < v + len(code) and r in f.at: T.add(f.at[r])
        f.nt = len(T)
        for k in ind: f.succ[k] += sorted(T)
    # stack height: offset of rsp from its value at entry, and registers that hold rsp+const
    f.sp = [None] * n; f.al = [None] * n; todo = [(0, 0, {})]
    while todo:
        k, h, al = todo.pop()
        while True:
            if f.sp[k] is not None:
                keep = {r: o for r, o in f.al[k].items() if al.get(r) == o}
                if keep == f.al[k]: break
                f.al[k] = keep; al = dict(keep); h = f.sp[k]
            else: f.sp[k] = h; f.al[k] = dict(al)
            i = f.ins[k]; m = i.mnemonic; ops = i.operands; al = dict(al)
            _, w = i.regs_access(); W = {FAM.get(i.reg_name(r)) for r in w}
            if m == 'push': h -= 8
            elif m == 'pop': h += 8; [al.pop(x, None) for x in W]
            elif m in ('sub', 'add') and ops[0].type == X86_OP_REG and ops[0].reg == X86_REG_RSP and ops[1].type == X86_OP_IMM: h += ops[1].imm * (1 if m == 'add' else -1)
            elif m in ('lea', 'mov') and ops[0].type == X86_OP_REG and ops[0].size == 8 and ((m == 'mov' and ops[1].type == X86_OP_REG) or m == 'lea'):
                d = i.reg_name(ops[0].reg)
                if m == 'mov': s, disp = i.reg_name(ops[1].reg), 0
                else:
                    mm = ops[1].mem; s, disp = (i.reg_name(mm.base) if mm.base and not mm.index else None), mm.disp
                o = h + disp if s == 'rsp' else (al[s] + disp if s in al else None)
                if d == 'rsp': h = o if o is not None else h
                elif o is None: al.pop(d, None)
                else: al[d] = o
            else: [al.pop(x, None) for x in W]
            if m == 'call': [al.pop(x, None) for x in VOL]
            s = f.succ[k]
            if not s: break
            for q in s[1:]: todo.append((q, h, dict(al)))
            k = s[0]
    _I[v] = f; return f
def slot(f, k, op):
    m = op.mem; b = f.ins[k].reg_name(m.base) if m.base else None
    if f.sp[k] is None: return None
    if b == 'rsp' : o = f.sp[k] + m.disp
    elif b in f.al[k]: o = f.al[k][b] + m.disp
    else: return None
    return o if not m.index else ('idx', o)
def body(v, idx, depth=0, seen=None):
    """events on the incoming value of argument idx: list of strings (empty: never used)"""
    seen = seen if seen is not None else set()
    if (v, idx) in seen: return []
    seen.add((v, idx)); f = load(v); n = len(f.ins); st = [None] * n; ev = {}
    init = frozenset([ARG[idx]] if idx < 4 else [8 + 8 * idx]); todo = [(0, init)]
    while todo:
        k, s = todo.pop()
        if st[k] is not None and s <= st[k]: continue
        st[k] = s = frozenset(s | (st[k] or frozenset())); i = f.ins[k]; m = i.mnemonic; ops = i.operands; t = set(s); r, w = i.regs_access()
        R = {FAM.get(i.reg_name(x)) for x in r}; W = {FAM.get(i.reg_name(x)) for x in w}; zero = m in ('xor', 'sub', 'pxor') and len(ops) == 2 and ops[0].type == ops[1].type == X86_OP_REG and ops[0].reg == ops[1].reg
        if zero: R = set()
        copy = None
        if m == 'mov' and len(ops) == 2:
            if ops[1].type == X86_OP_REG and FAM.get(i.reg_name(ops[1].reg)) in s:
                if ops[0].type == X86_OP_REG: copy = FAM.get(i.reg_name(ops[0].reg)); R -= {FAM.get(i.reg_name(ops[1].reg))}
                elif isinstance(slot(f, k, ops[0]), int): copy = slot(f, k, ops[0]); R -= {FAM.get(i.reg_name(ops[1].reg))}
        for op in ops:
            if op.type == X86_OP_MEM and m not in ('nop', 'prefetchw', 'prefetcht0'):
                o = slot(f, k, op)
                if m == 'lea':
                    if isinstance(o, int) and any(isinstance(x, int) and o <= x < o + 8 for x in s): ev.setdefault('ADDRESS of its slot taken at %x +%x' % (i.address, i.address - v), 0)
                    continue
                if isinstance(o, tuple): continue
                if o is not None and op.access & capstone.CS_AC_READ and any(isinstance(x, int) and o < x + 8 and x < o + max(op.size, 1) for x in s):
                    if m == 'mov' and ops[0].type == X86_OP_REG and o in s: copy = FAM.get(i.reg_name(ops[0].reg))
                    else: ev['READ (slot) at %x +%x: %s %s' % (i.address, i.address - v, m, i.op_str)] = 1
                if o is not None and op.access & capstone.CS_AC_WRITE:
                    for x in list(t):
                        if isinstance(x, int) and o <= x and x < o + max(op.size, 1): t.discard(x)       # overwritten from its first byte on
        if m == 'push' and ops[0].type == X86_OP_REG and FAM.get(i.reg_name(ops[0].reg)) in s: copy = f.sp[k] - 8; R -= {FAM.get(i.reg_name(ops[0].reg))}
        out = None
        if m == 'call' or (m == 'jmp' and not f.succ[k]):
            tg = ops[0].imm if ops[0].type == X86_OP_IMM else None
            base = f.sp[k]
            for a in range(4):
                if ARG[a] in s:
                    if tg in FS:
                        sub = body(tg, a, depth + 1, seen) if depth < 6 else ['depth']
                        if sub: ev['PASS to %x as argument %d at +%x: %s' % (tg, a, i.address - v, '; '.join(sub[:2]))] = 1
                        else: ev.setdefault('(handed to %x as argument %d at +%x, which never uses it)' % (tg, a, i.address - v), 0)
                    else: ev.setdefault('REACHES an indirect call or import at %x +%x in %s: %s' % (i.address, i.address - v, ARG[a], i.op_str), 0)
            R -= set(ARG)
            if m == 'call': W |= VOL
            for x in s:
                if isinstance(x, int) and base is not None and m == 'call' and x >= base + 0x20 and x < base + 0x70 and x <= 0: ev['PASS on the stack at +%x' % (i.address - v)] = 1
        hit = (R & s)
        if hit: ev['READ at %x +%x: %s %s' % (i.address, i.address - v, m, i.op_str)] = 1
        if m not in ('push',) : t -= W
        if copy is not None: t.add(copy)
        for q in f.succ[k]: todo.append((q, frozenset(t)))
    return list(ev)
def sites(v, idx):
    out = []; reg = ARG[idx] if idx < 4 else None
    for f0, a, op in CALLS.get(v, []):
        f = load(f0)
        if a not in f.at and not (op & 0xF0 == 0x80 and a - 1 in f.at): continue         # bytes inside another instruction
        k = f.at[a] if a in f.at else f.at[a - 1]; pred = [[] for _ in f.ins]
        if not hasattr(f, 'pred'):
            for x, s in enumerate(f.succ):
                for y in s: pred[y].append(x)
            f.pred = pred
        res = set(); seen = set(); todo = [(p, 0) for p in f.pred[k]]; want = (f.sp[k] + 0x20 + 8 * (idx - 4)) if idx >= 4 and f.sp[k] is not None else None
        if not f.pred[k]: res.add('entry')
        rd = set()
        while todo:
            q, read = todo.pop()
            if (q, read) in seen: continue
            seen.add((q, read)); i = f.ins[q]; r, w = i.regs_access(); R = {FAM.get(i.reg_name(x)) for x in r}; W = {FAM.get(i.reg_name(x)) for x in w}
            zero = i.mnemonic in ('xor', 'sub') and len(i.operands) == 2 and i.operands[1].type == X86_OP_REG and i.operands[0].type == X86_OP_REG and i.operands[0].reg == i.operands[1].reg
            if i.mnemonic == 'call': res.add('call'); continue
            if reg:
                if reg in W: res.add(('used' if read else 'SET?') + ' %x: %s %s' % (i.address, i.mnemonic, i.op_str)); continue
                if reg in R: read = 1
            else:
                hit = False
                for o in i.operands:
                    if o.type == X86_OP_MEM and o.access & capstone.CS_AC_WRITE:
                        s = slot(f, q, o)
                        if isinstance(s, int) and s <= want < s + max(o.size, 1): hit = True
                if hit: res.add('SET? %x: %s %s' % (i.address, i.mnemonic, i.op_str)); continue
            if not f.pred[q]: res.add('entry')
            for p in f.pred[q]: todo.append((p, read))
        out.append((f0, a, 'jmp' if op != 0xE8 else 'call', sorted(res)))
    return out
if __name__ == '__main__':
    for spec in sys.argv[1:]:
        c, i = spec.split(':'); v = int(c, 16); i = int(i)
        if v not in FS: print('==', spec, 'NOT A FUNCTION'); continue
        e = body(v, i); s = sites(v, i); bad = [x for x in s if any(y.startswith('SET?') for y in x[3]) or x[2] == 'jmp' or ('entry' in x[3] and x[2] == 'jmp')]
        hard = [x for x in e if x.startswith(('READ', 'PASS', 'ADDRESS', 'REACHES'))]
        print('== %x:%d  %s  sites %d, to look at %d, pointers %d, body %s' % (v, i, 'CLEAN' if not hard and not bad and s and not PTRS.get(v) else 'LOOK', len(s), len(bad), len(PTRS.get(v, [])), 'never uses it' if not hard else 'LOOK'))
        for x in e: print('   body:', x)
        for x in bad[:12]: print('   site %x in %x %s: %s' % (x[1], x[0], x[2], ' | '.join(x[3])))
        for x in PTRS.get(v, [])[:4]: print('   pointer:', x)
