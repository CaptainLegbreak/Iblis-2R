#!/usr/bin/env python3
"""Compare a function whose callee no longer takes one of its register arguments, where the argument moved the code around it.

LTCG removes the setup of an argument no callee reads (build/ltcg_dropped_args.json). tools/ltcg.py takes our setup out of
the finished code, which is enough as long as our compiler put everything else where retail put it. It counts the
instruction, though, when it orders the code that follows, up to hundreds of instructions further down (0x140F54B60), so
the rest can stand in another order that no constant in the argument's place changes.

As tools/stackargs.py does for arguments on the stack, this pass compiles a second copy of the unit in which the callee is
declared and called without the parameter: the argument never existed, as in retail. The source keeps its honest call. In the
copy the later arguments of the call sit one register too low (rdx for r8), so exactly their setups are given the register
they have in the original, and the result is compared byte for byte like any other.

Narrow on purpose. The pass refuses a callee unless all of this holds:
- the parameter is one of the first four and in the reviewed table, never one only ltcg_prove.py proved;
- the callee is a free function or a member with a `this`, returns no struct (its hidden pointer would count as an argument),
  and stackargs.variant() can leave the argument out of the preprocessed unit: only declared there, called by its name, the
  argument a constant, a string or a plain variable;
- the preprocessed unit as it is gives the function's code exactly as the unit itself does;
- no later argument would have to go from a register to the stack. A callee with more than four arguments keeps the parameter
  instead: the copy declares it a float and passes 0.0f. A float goes in the xmm register of its place, so no general register
  is set or taken for it, and every other argument stays where the original has it. What the copy has too much is one
  `xorps xmmN, xmmN` before each call, and exactly that instruction is taken out. It is refused unless it stands in the
  call's own block and nothing between it and the call names that xmm register. The place the float takes in the row of
  setups is the first, as the dropped argument's is, so the result is also compared with the simple setups after it moved up
  one place, by the rule and with the checks of tools/argslots.py;
- before every call of the callee in the function, each later argument is one instruction in the call's own block that sets
  its register and nothing else;
- from such a setup to the call, only other setups of the same call may read the register it leaves (`lea ecx, [r8+6]`,
  where r8 holds the 0 of a later argument); they are renamed with it. Nothing else reads or writes that register, and
  nothing uses the register it takes. So nothing but the call and its own setups sees the new names.
Only the register's name changes in a setup, and with it the prefix byte and so perhaps the length (`mov edx, 5` is one byte
shorter than `mov r8d, 5`); the code behind moves as in stackargs.py. No instruction changes its place.

attempt() makes the copy; match.py compares it as its last attempt and labels the result. Tests: tools/regargs_test.py.
"""
import os, re, shutil, sys, tempfile
import capstone
from capstone import x86
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import *
import argslots, ltcg, stackargs, standin
from stackargs import Refused

# match.py runs this pass while this is True.
ENABLED = True

# a string in the argument's place does nothing either (blank()ed: x for each character)
STRING = re.compile(r'^(?:\(\s*[A-Za-z_][\w\s\*]*\)\s*)*(?:(?:L|u8|u|U)?"x*"\s*)+$')
NUMBER = (1, 2, 8, 9)                                       # rcx, rdx, r8, r9 as the instruction encodes them


def lists(name):
    """How many arguments a call of the mangled `name` passes that the source's list doesn't show: 1 for a member's `this`,
    0 for a free function. Raises Refused where that can't be told, or where a struct is returned."""
    m = re.match(r'\?[^?@][^@]*@((?:[^@?]+@)*)@(Y|[A-Z]E?[A-D]?)A(.*)', name)
    if not m:
        raise Refused('the name %s does not say what the callee takes' % name)
    scope, kind, rest = m.groups()
    if rest[:1] == '?':
        raise Refused('%s returns a struct' % undecorate_base(name))
    if kind == 'Y':
        return 0
    if kind[0] in 'CKS':                                    # a static member
        return 0
    if kind[0] in 'AIQBJREMU' and scope:
        return 1
    raise Refused('the name %s does not say what the callee takes' % name)


def wanted(obj, fsym, marker_for):
    """({callee: (the name the source calls it by, its reviewed dropped register parameters counted in the source's list, how
    many arguments the list doesn't show)}, [why a callee is left as it is]) for the callees `fsym` calls."""
    rev, out, no = ltcg.reviewed(), {}, []
    for off, idx, kind in obj.sections[fsym['sec'] - 1]['relocs']:
        sym = obj.symbols[idx]
        callee = marker_for(sym) if kind.startswith('REL32') else None
        params = [p for p in rev.get(callee, ()) if p < 4]
        if not params or callee in out:
            continue
        try:
            hidden = lists(sym['name'])
            if min(params) < hidden:
                raise Refused("%s drops its `this`" % undecorate_base(sym['name']))
            out[callee] = undecorate_base(sym['name']).split('::')[-1], sorted(p - hidden for p in params), hidden
        except Refused as e:
            no.append(str(e))
    return out, no


def number(reg):
    """The number an instruction encodes for one of the four argument registers, of any width; None for another register."""
    return next((n for n, regs in zip(NUMBER, ltcg.ARG_REGS) if reg in regs), None)


def renamed(ins, dest, reads):
    """The bytes of `ins`, an instruction that only sets a register, with other argument registers: number `dest` for the one it
    sets (None: as it is) and `reads` {old number: new} for the ones it reads."""
    b, at = bytes(ins.bytes), 0
    while b[at] in (0x66, 0xF2, 0xF3):
        at += 1
    rex, has = (b[at] & 15, 1) if 0x40 <= b[at] <= 0x4F else (0, 0)
    head, rest = b[:at], bytearray(b[at + has:])
    two = rest[0] == 0x0F
    op = rest[1] if two else rest[0]
    m = 2 if two else 1
    old = rest[m] >> 3 & 7 | (rex & 4) << 1 if m < len(rest) else 0

    def put(at, shift, bit, value):
        nonlocal rex
        rest[at] = rest[at] & ~(7 << shift) & 0xFF | (value & 7) << shift
        rex = rex & ~bit | (bit if value >> 3 else 0)
    if not two and 0xB0 <= op <= 0xBF:                      # mov r, imm
        if dest is not None:
            put(0, 0, 1, dest)
    else:
        same = not two and op in (0x30, 0x31, 0x32, 0x33, 0x2B, 0x29) and rest[m] >> 6 == 3 and (rest[m] >> 3 & 7 | (rex & 4) << 1) == (rest[m] & 7 | (rex & 1) << 3)
        into_reg = not two and op in (0x8A, 0x8B, 0x8D, 0x63) or two and op in (0xB6, 0xB7, 0xBE, 0xBF)
        into_rm = not two and op in (0x88, 0x89, 0xC6, 0xC7)
        if not (same or into_reg or into_rm):
            raise Refused('a setup of another kind (%s %s)' % (ins.mnemonic, ins.op_str))
        if same:                                            # xor r, r
            if dest is not None:
                put(m, 3, 4, dest)
                put(m, 0, 1, dest)
        else:
            direct = rest[m] >> 6 == 3
            if into_rm and not direct:
                raise Refused('a setup writes memory')
            if op not in (0xC6, 0xC7) or two:                           # the /reg field of C7 is part of the opcode
                put(m, 3, 4, (dest if dest is not None else old) if into_reg else reads.get(old, old))
            sib = not direct and rest[m] & 7 == 4
            low = (m + 1 if sib else m)
            if sib:
                index = rest[low] >> 3 & 7 | (rex & 2) << 2
                put(low, 3, 2, reads.get(index, index))
            none = not direct and rest[m] >> 6 == 0 and rest[low] & 7 == 5   # no base: rip or a plain address
            if not none:
                base = rest[low] & 7 | (rex & 1) << 3
                put(low, 0, 1, (dest if dest is not None else base) if into_rm else reads.get(base, base))
    byte = has and (two and op in (0xB6, 0xBE) or not two and (op in (0x30, 0x32, 0x88, 0x8A, 0xC6) or 0xB0 <= op <= 0xB7))               # a REX prefix can name sil, dil and the like
    out = head + (bytes([0x40 | rex]) if rex or byte else b'') + bytes(rest)
    got = list(ltcg._md().disasm(out, ins.address))
    if len(got) != 1 or got[0].size != len(out) or not _same_but(ins, got[0], dest, reads):
        raise Refused('the setup `%s %s` cannot be renamed' % (ins.mnemonic, ins.op_str))
    return out


def _same_but(old, new, dest, reads):
    """Is `new` the instruction `old` with nothing changed but the registers renamed as asked?"""
    def reg(r, written):
        n = number(r)
        to = dest if written else reads.get(n, n)
        if n is None or to is None or to == n:
            return r
        return WIDTHS[NUMBER.index(to)][WIDTHS[NUMBER.index(n)].index(r)]
    if old.id != new.id or len(old.operands) != len(new.operands):
        return False
    same = old.id == x86.X86_INS_XOR or old.id == x86.X86_INS_SUB
    for k, (a, b) in enumerate(zip(old.operands, new.operands)):
        if a.type != b.type or a.size != b.size:
            return False
        if a.type == x86.X86_OP_REG and reg(a.reg, k == 0 or same) != b.reg:
            return False
        if a.type == x86.X86_OP_IMM and a.imm != b.imm:
            return False
        if a.type == x86.X86_OP_MEM and (reg(a.mem.base, False), reg(a.mem.index, False), a.mem.scale, a.mem.disp, a.mem.segment) != (
                b.mem.base, b.mem.index, b.mem.scale, b.mem.disp, b.mem.segment):
            return False
    return True


# the four argument registers by width, in the same order for each
WIDTHS = [[x86.X86_REG_RCX, x86.X86_REG_ECX, x86.X86_REG_CX, x86.X86_REG_CL], [x86.X86_REG_RDX, x86.X86_REG_EDX, x86.X86_REG_DX, x86.X86_REG_DL],
          [x86.X86_REG_R8, x86.X86_REG_R8D, x86.X86_REG_R8W, x86.X86_REG_R8B], [x86.X86_REG_R9, x86.X86_REG_R9D, x86.X86_REG_R9W, x86.X86_REG_R9B]]


def around_call(insns, k, moves, passed, starts, where):
    """{index: (new number of the register it sets or None, {old number: new} for what it reads)} of the setups to rename for the
    call insns[k], whose copy passes `passed` arguments in registers and moves argument q to moves[q]."""
    block, j = [], k - 1
    while j >= 0 and k - j <= 40 and not any(insns[j].group(g) for g in (capstone.CS_GRP_JUMP, capstone.CS_GRP_CALL, capstone.CS_GRP_RET)):
        block.append(j)
        if insns[j].address in starts:                      # a branch lands here: what is before may not run
            break
        j -= 1
    last = {}                                               # argument -> its setup: the last write of its register
    for a in range(passed):
        j = next((j for j in block if ltcg._writes(insns[j], ltcg.ARG_REGS[a])), None)
        if j is not None and ltcg._writes_only(insns[j], ltcg.ARG_REGS[a]):
            last[a] = j
        elif a in moves:
            raise Refused('no single setup of argument %d before the call at %s' % (moves[a] + 1, where))
    if len(set(last.values())) != len(last):
        raise Refused('one instruction sets two arguments before the call at %s' % where)
    taken = {p: last[q] for q, p in moves.items()}          # original argument -> since when its register holds the new value
    out = {}
    for j in block:
        ins, reads, dest = insns[j], {}, None
        clears = ins.id in (x86.X86_INS_XOR, x86.X86_INS_SUB) and len(ins.operands) == 2 and ins.operands[0].type == ins.operands[1].type == x86.X86_OP_REG \
            and ins.operands[0].reg == ins.operands[1].reg
        for a, regs in enumerate(ltcg.ARG_REGS):
            write, read = ltcg._writes(ins, regs), not clears and ltcg._reads(ins, regs)
            if a in moves and j == last[a]:
                if read:
                    raise Refused('a setup reads its own register before the call at %s' % where)
                dest = NUMBER[moves[a]]
            elif a in moves and j > last[a]:
                if read and j not in last.values() or write:
                    raise Refused('the register of argument %d is used for something else before the call at %s' % (moves[a] + 1, where))
                if read:
                    reads[NUMBER[a]] = NUMBER[moves[a]]
            elif (read or write) and a in taken and j > taken[a]:
                raise Refused('the register of argument %d is not free before the call at %s' % (a + 1, where))
        if dest is not None or reads:
            out[j] = (dest, reads)
    return out


def shift(obj, fsym, marker_for, callee, params, count):
    """(a copy of obj, the places of the calls): in the function `fsym` of the edited copy, the setups of the arguments that
    stood after a parameter left out go to the registers they have in the original. `params` and `count` count every
    argument of the original call, `this` included."""
    left = [p for p in range(count) if p not in params]     # position in the copy -> position in the original
    if any(q < 4 <= p for q, p in enumerate(left)):
        raise Refused('a later argument belongs on the stack')
    moves = {q: p for q, p in enumerate(left) if q != p}
    sec = obj.sections[fsym['sec'] - 1]
    start, end = stackargs._span(obj, fsym)
    # its jump tables follow the code and aren't instructions (as in ltcg.strip())
    end = min([obj.symbols[idx]['value'] for off, idx, kind in sec['relocs'] if kind == 'ADDR32NB' and obj.symbols[idx]['sec'] == fsym['sec']
               and start <= off < obj.symbols[idx]['value'] < end] + [end])
    rel = {off: idx for off, idx, kind in sec['relocs'] if kind.startswith('REL32')}
    insns = list(ltcg._md().disasm(bytes(sec['data'][start:end]), start))
    starts = {i.operands[0].imm for i in insns if i.group(capstone.CS_GRP_JUMP) and i.operands and i.operands[0].type == x86.X86_OP_IMM
              and not any(o in rel for o in range(i.address, i.address + i.size))}
    repl, calls = {}, []
    for k, ins in enumerate(insns):
        idx = rel.get(ins.address + 1) if ins.size == 5 else None
        if idx is None or marker_for(obj.symbols[idx]) != callee:
            continue
        where = '+%#x' % (ins.address - start)
        for j, (dest, reads) in around_call(insns, k, moves, len(left), starts, where).items():
            if insns[j].address in repl:
                raise Refused('a setup shared by two calls')
            repl[insns[j].address] = renamed(insns[j], dest, reads)
        calls.append(where)
    if not calls:
        raise Refused('no call of the callee in the function')
    return (stackargs._rewrite(obj, fsym, insns, repl) if repl else obj), calls


def without_floats(obj, fsym, marker_for, callee, params, up=False):
    """(a copy of `obj` in which the setups of the float arguments `params` of `callee` are taken out of `fsym`, where its calls
    are). Each has to be one `xorps xmmN, xmmN` in the call's own block with nothing behind it that names the register. With `up`,
    the simple setups after it first move up one place, by the rule of tools/argslots.py and with its checks."""
    sec, (start, end) = obj.sections[fsym['sec'] - 1], stackargs._span(obj, fsym)
    end = min([obj.symbols[idx]['value'] for off, idx, kind in sec['relocs'] if kind == 'ADDR32NB' and obj.symbols[idx]['sec'] == fsym['sec']
               and start <= off < obj.symbols[idx]['value'] < end] + [end])
    rel = {off: idx for off, idx, kind in sec['relocs'] if kind.startswith('REL32')}
    insns = list(ltcg._md().disasm(bytes(sec['data'][start:end]), start))
    starts = {i.operands[0].imm for i in insns if i.group(capstone.CS_GRP_JUMP) and i.operands and i.operands[0].type == x86.X86_OP_IMM
              and not any(o in rel for o in range(i.address, i.address + i.size))}
    repl, calls, layouts, pointed = {}, [], [], argslots._pointed_at(obj, fsym) if up else ()
    for k, ins in enumerate(insns):
        idx = rel.get(ins.address + 1) if ins.size == 5 else None
        if idx is None or marker_for(obj.symbols[idx]) != callee:
            continue
        where = '+%#x' % (ins.address - start)
        for p in params:
            j = k - 1
            while True:
                if j < 0 or any(insns[j].group(g) for g in (capstone.CS_GRP_JUMP, capstone.CS_GRP_CALL, capstone.CS_GRP_RET)):
                    raise Refused('no setup of the float in the block of the call at %s' % where)
                if bytes(insns[j].bytes) == bytes((0x0F, 0x57, 0xC0 | p * 9)):
                    break
                if re.search(r'\b[xyz]mm%d\b' % p, insns[j].op_str) or insns[j].address in starts:
                    raise Refused('the float of the call at %s is not one xorps of its own' % where)
                j -= 1
            repl[insns[j].address] = b''
            layout = argslots._layout(insns, k, p, starts, j) if up else None
            if layout and not any(insns[layout[0][0]].address < o < insns[layout[-1][0]].address + insns[layout[-1][0]].size for o in pointed) \
                    and not any(l[0][0] <= layout[-1][0] and layout[0][0] <= l[-1][0] for l in layouts):
                layouts.append(layout)
        calls.append(where)
    if not calls:
        raise Refused('no call of the callee in the function')
    if up:
        if not layouts:
            return None, calls
        for layout in layouts:                              # the float's place moves with it
            at, places = insns[layout[0][0]].address, {}
            for _, i in layout:
                places[insns[i].address] = at
                at += insns[i].size
            repl = {places.get(a, a): b for a, b in repl.items()}
        obj = argslots._moved(obj, fsym, insns, layouts)
        insns = list(ltcg._md().disasm(bytes(obj.sections[fsym['sec'] - 1]['data'][start:end]), start))
    return stackargs._rewrite(obj, obj.symbols[fsym['idx']], insns, repl), calls


def attempt(src, obj, fsym, marker_for, up=None, floats=False):
    """(the object of the unit compiled without the dropped register parameters of the callees `fsym` calls, their later
    arguments in the original's registers, its symbol of the function, one record per callee and parameter for the result, [why a
    callee is left as it is]); (None, None, [], [...]) when there is nothing to do. With `floats`, a callee with arguments on the stack
    keeps the parameter as a float, and there is nothing to do without one. `up`: a list that gets the same once more, with the setups
    after a float moved up one place, where there are any."""
    todo, no = wanted(obj, fsym, marker_for)
    if not todo:
        return None, None, [], no
    tmp = tempfile.mkdtemp(prefix='regargs.', dir=os.path.dirname(os.path.abspath(src)))

    def build(text):
        p, o = os.path.join(tmp, 'copy.cpp'), os.path.join(tmp, 'copy.obj')
        open(p, 'w', encoding='latin-1', newline='').write(text)
        if os.path.exists(o):
            os.remove(o)
        code, out = run_cl([p], o, unit_flags(src))
        if code or not os.path.exists(o):
            raise Refused('the copy does not compile: %s' % ([l for l in out.splitlines() if 'error' in l] or ['?'])[0][-200:])
        made = Obj(o)
        fs = [s for s in made.functions() if s['name'] == fsym['name']]
        if len(fs) != 1:
            raise Refused('the function has another name in the copy')
        return made, fs[0]
    try:
        unit, counts, done, kept = standin.preprocessed(src, tmp), {}, {}, set()
        unit = re.sub(r'^[ \t]*#line\b[^\n]*', '', unit, flags=re.M)
        text = unit
        for callee, (name, params, hidden) in todo.items():
            try:
                if len({s['name'] for s in obj.symbols.values() if s['type'] == 0x20 and undecorate_base(s['name']).split('::')[-1] == name}) != 1:
                    raise Refused('two functions are called %s' % name)
                edited, n = stackargs.variant(text, name, params, also=STRING)
                if n + hidden > 4:                          # the later arguments on the stack must stay there
                    if not floats:
                        raise Refused('%s takes a later argument on the stack' % name)
                    edited, n = stackargs.variant(text, name, params, also=STRING, fill='0.0f', kind='float')
                    kept.add(callee)
                text, counts[callee], done[callee] = edited, n + hidden, (name, [p + hidden for p in params])
            except Refused as e:
                no.append(str(e))
        if not done or floats and not kept:
            return None, None, [], no
        same, s0 = build(unit)
        if standin._body(same, s0) != standin._body(obj, obj.symbols[fsym['idx']]):
            raise Refused('the preprocessed unit gives other code than the unit itself')
        new, sym = build(text)
    finally:
        shutil.rmtree(tmp, ignore_errors=True)
    def finish(new, higher):
        recs, any_up = [], False
        for callee, (name, params) in done.items():
            try:
                if callee in kept:
                    made, calls = without_floats(new, new.symbols[sym['idx']], marker_for, callee, params, True) if higher else (None, [])
                    any_up = any_up or made is not None
                    if made is None:
                        made, calls = without_floats(new, new.symbols[sym['idx']], marker_for, callee, params)
                    new = made
                else:
                    new, calls = shift(new, new.symbols[sym['idx']], marker_for, callee, params, counts[callee])
            except Refused as e:
                raise Refused('%s: %s' % (name, e))
            recs += [dict(at=', '.join(calls), callee=va_key(callee), name=name, argument=p + 1, left_out=True,
                          removed='xorps xmm%d, xmm%d: the call was compiled with a float in this place' % (p, p) if callee in kept else
                          'nothing: the call was compiled without this argument, the later ones set in their own registers',
                          bytes='0f57%02x' % (0xC0 | p * 9) if callee in kept else '') for p in params]
        return (new, new.symbols[sym['idx']], recs) if any_up or not higher else None
    first = finish(new, False)
    if up is not None and kept:
        try:
            up.append(finish(new, True))
        except Refused as e:
            no.append(str(e))
    if up:
        up[:] = [u for u in up if u]
    return first + (no,)
