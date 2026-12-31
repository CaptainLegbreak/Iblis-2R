#!/usr/bin/env python3
"""Compare a function whose callee no longer takes one of its register arguments and also takes arguments on the stack.

LTCG removes the setup of an argument no callee reads (build/ltcg_dropped_args.json, tools/ltcg.py). The compiler gives the
setups of a call's register arguments their places one after another. In the original the dropped setup isn't there, so the
ones after it stand one place further up. Our compiler places all of them, and taking the dropped one out afterwards leaves
the others where they were:

    ours, the dropped `xor edx, edx` still in    ours without it         the original
        xor  edx, edx                                                        mov  rcx, r15
        mov  [rbp+10h], rax                          mov  [rbp+10h], rax     mov  [rbp+10h], rax
        mov  rcx, r15                                mov  rcx, r15
        call callee                                  call callee             call callee

tools/regargs.py settles this for a callee with up to four arguments: it compiles the unit without the parameter. With more
arguments that isn't possible, because the fifth would move from the stack into a register and the call would be another one.
So this pass moves the setups themselves, by one rule and nothing else:

    the simple setups of the same call that stand after the dropped one each take the place of the one before them, up to the first
    that can't, and the dropped one takes the last place, from where tools/ltcg.py removes it as always.

It can't change what the program does, and it doesn't rely on the compiler for that: every instruction is still there, once,
with the same bytes, and two instructions change their order only when neither writes anything the other reads or writes
(`independent`: registers of any width, the flags, and memory, which a simple setup never touches).

Narrow on purpose. For a call, the pass does nothing unless all of this holds:
- the callee is in the reviewed table with a dropped argument in rcx, rdx, r8 or r9, never only in ltcg_prove.py's;
- the setup of that argument, and every one that moves, is found as tools/ltcg.py finds it: the last instruction before the call
  that writes the register, in the call's own block, and it writes nothing else;
- one that moves is `mov reg, reg`, `mov reg, constant` or `xor reg, reg`: it reads no memory;
- nothing outside the function's code (an exception state, a label, an unwind record) points between the moved instructions.
A load (`mov r8d, [rbx+4]`) stays where it is and the row goes on behind it; any other setup (`lea`, a sum) ends the row.
There is nothing to choose: every call of the function that the rule fits is changed at once, and the one result is compared byte for
byte like any other. The original is only read by that compare.

attempt() gives the changed copy; match.py compares it when the ordinary passes say DIFF, and labels the result. Tests: tools/argslots_test.py.
"""
import copy, itertools, os, struct, sys
import capstone
from capstone import x86
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import *
import ltcg

# match.py runs this pass while this is True.
ENABLED = True


def simple(ins, regs, least=1):
    """Is `ins` a setup that may move: a register or a constant into one argument register, or that register cleared?"""
    ops = ins.operands
    if len(ops) != 2 or ops[0].type != x86.X86_OP_REG or ops[0].reg not in regs or ops[0].size < least:
        return False
    if ins.id in (x86.X86_INS_MOV, x86.X86_INS_MOVABS):
        return ops[1].type in (x86.X86_OP_REG, x86.X86_OP_IMM)
    return ins.id == x86.X86_INS_XOR and ops[1].type == x86.X86_OP_REG and ops[1].reg == ops[0].reg


WHOLE = {}
for _group in (('rax eax ax al ah', 'rbx ebx bx bl bh', 'rcx ecx cx cl ch', 'rdx edx dx dl dh', 'rsi esi si sil', 'rdi edi di dil', 'rbp ebp bp bpl', 'rsp esp sp spl')
               + tuple('r%d r%dd r%dw r%db' % (n, n, n, n) for n in range(8, 16))):
    for _name in _group.split():
        WHOLE[_name] = _group.split()[0]


def uses(ins):
    """(the registers `ins` reads, those it writes), each by the name of its full width; `flags` for the flags."""
    read, write = ins.regs_access()
    return tuple({WHOLE.get(ins.reg_name(r), 'flags' if ins.reg_name(r) in ('eflags', 'rflags') else ins.reg_name(r)) for r in regs} for regs in (read, write))


def independent(a, b):
    """May two instructions, one of them a simple setup, change their order? Only when neither writes what the other uses."""
    (ra, wa), (rb, wb) = uses(a), uses(b)
    cleared = {i: i.id == x86.X86_INS_XOR for i in (a, b)}  # `xor r, r` reads nothing, whatever the register held
    if cleared[a] and a.operands[0].type == a.operands[1].type and a.operands[0].reg == a.operands[1].reg:
        ra = set()
    if cleared[b] and b.operands[0].type == b.operands[1].type and b.operands[0].reg == b.operands[1].reg:
        rb = set()
    return not (wa & (rb | wb) or wb & ra)


def _layout(insns, k, p, starts, j=None):
    """[(index, index of the instruction that stands there afterwards)] for the call insns[k] and its dropped argument p, or
    None when nothing moves. `j`: the argument's setup, when tools/regargs.py has made it a float."""
    if j is None:
        j = ltcg.setups_before(insns, k, p, starts)
        if j is None or not simple(insns[j], ltcg.ARG_REGS[p], 1):
            return None
    chain = [j]
    for i in range(j + 1, k):
        q = next((q for q, regs in enumerate(ltcg.ARG_REGS) if q != p and ltcg.setups_before(insns, k, q, starts) == i), None)
        if q is None:
            continue
        if simple(insns[i], ltcg.ARG_REGS[q]):
            chain.append(i)
        elif not (insns[i].id != x86.X86_INS_LEA and any(o.type == x86.X86_OP_MEM for o in insns[i].operands)):
            break                                           # a load is placed by when its value is there, not in this row
    while len(chain) > 1:                                   # where one can't move, the ones before it still can
        after = _order(insns, chain, k)
        if after:
            return [(j + n, i) for n, i in enumerate(after)]
        chain.pop()
    return None


def _order(insns, chain, k):
    """The instructions from the first of `chain` to its last in their new order, or None where two that depend on each other would
    change places."""
    j = chain[0]
    after = list(range(j, chain[-1] + 1))
    for here, there in zip(chain, chain[1:] + chain[:1]):
        after[here - j] = there
    place = {i: n for n, i in enumerate(after)}
    for a, b in itertools.combinations(range(j, chain[-1] + 1), 2):
        if place[a] > place[b] and not independent(insns[a], insns[b]):
            return None
    return after if _flags_kept(insns, after, chain[-1] + 1) else None


def _flags_kept(insns, after, k):
    """Does the last instruction that writes the flags stay the last one, or does nothing read them before the call?"""
    def last(order):
        return next((i for i in reversed(order) if 'flags' in uses(insns[i])[1]), None)
    if last(sorted(after)) == last(after):
        return True
    for i in range(k, len(insns)):
        read, write = uses(insns[i])
        if 'flags' in read:
            return False
        if 'flags' in write or insns[i].group(capstone.CS_GRP_CALL):
            return True
    return False


def _pointed_at(obj, fsym):
    """The offsets in the function's section that a symbol or a record elsewhere points at."""
    out = {s['value'] for s in obj.symbols.values() if s['sec'] == fsym['sec']}
    for si, sec in enumerate(obj.sections):
        if si == fsym['sec'] - 1:
            continue
        for off, idx, kind in sec['relocs']:
            t = obj.symbols[idx]
            if t['sec'] == fsym['sec']:
                size = 8 if kind == 'ADDR64' else 4
                out.add(t['value'] + int.from_bytes(sec['data'][off:off + size], 'little', signed=True))
    return out


def _moved(obj, fsym, insns, layouts):
    """A copy of `obj` with the instructions of `layouts` in their new order. Each keeps its bytes and its relocations."""
    sec = obj.sections[fsym['sec'] - 1]
    data, relocs = bytearray(sec['data']), dict()
    for layout in layouts:
        at = insns[layout[0][0]].address
        for _, i in layout:
            ins = insns[i]
            data[at:at + ins.size] = ins.bytes
            relocs[ins.address] = (ins.size, at)
            at += ins.size

    def new(off):
        return next((at + off - a for a, (size, at) in relocs.items() if a <= off < a + size), off)
    out = copy.copy(obj)
    out.sections = [dict(s) for s in obj.sections]
    out.symbols = {k: dict(s) for k, s in obj.symbols.items()}
    out.sections[fsym['sec'] - 1].update(data=bytes(data), relocs=[(new(off), idx, kind) for off, idx, kind in sec['relocs']])
    return out


def attempt(obj, fsym, marker_for):
    """Yields (a copy of the object, [a record for each call whose setups moved]) once; nothing where the rule doesn't apply."""
    rev = ltcg.reviewed()
    sec = obj.sections[fsym['sec'] - 1]
    start = fsym['value']
    end = min([s['value'] for s in obj.symbols.values() if s['sec'] == fsym['sec'] and s['type'] == 0x20 and s['value'] > start]
              + [obj.symbols[idx]['value'] for off, idx, kind in sec['relocs'] if kind == 'ADDR32NB' and obj.symbols[idx]['sec'] == fsym['sec']
                 and start <= off < obj.symbols[idx]['value']] + [len(sec['data'])])
    rel = {off: idx for off, idx, kind in sec['relocs'] if kind.startswith('REL32')}
    insns = list(ltcg._md().disasm(bytes(sec['data'][start:end]), start))
    if not insns or insns[-1].address + insns[-1].size != end:
        return
    starts = {i.operands[0].imm for i in insns if i.group(capstone.CS_GRP_JUMP) and i.operands and i.operands[0].type == x86.X86_OP_IMM
              and not any(o in rel for o in range(i.address, i.address + i.size))}
    pointed, found = _pointed_at(obj, fsym), []
    for k, ins in enumerate(insns):
        idx = rel.get(ins.address + 1) if ins.size == 5 and ins.mnemonic == 'call' else None
        callee = marker_for(obj.symbols[idx]) if idx is not None else None
        for p in sorted(rev.get(callee, ())):
            layout = _layout(insns, k, p, starts) if p < 4 else None
            if layout is None:
                continue
            first, last = insns[layout[0][0]].address, insns[layout[-1][0]].address + insns[layout[-1][0]].size
            if any(first < o < last for o in pointed) or any(l[0][0] <= layout[-1][0] and layout[0][0] <= l[-1][0] for l, _ in found):
                continue
            found.append((layout, dict(at='+%#x' % (ins.address - start), callee=va_key(callee), argument=p + 1, name=undecorate_base(obj.symbols[idx]['name']),
                                       moved=['%s %s' % (insns[i].mnemonic, insns[i].op_str) for n, i in layout if n > 0 and i > n])))
            break
    if found:
        yield _moved(obj, fsym, insns, [l for l, _ in found]), [r for _, r in found]
