#!/usr/bin/env python3
"""Compare a function whose callee no longer takes one of its stack arguments.

LTCG removes the setup of an argument no callee reads (build/ltcg_dropped_args.json, tools/ltcg.py). When the argument
travels on the stack, the retail compiler scheduled the call without that store, while ours placed the other setups
around it: taking the store out afterwards leaves them in another order. This pass compiles a second copy of the unit
in which the callee is declared and called without that parameter, so the compiler schedules the call as retail did. In
that copy the later stack arguments of the call sit 8 bytes lower than in the original, which keeps the unused slot, so
exactly those stores are moved up by 8, and the result is compared byte for byte like any other.

Narrow on purpose. The pass refuses unless all of this holds:
- the parameter is a stack argument in the reviewed table, never one only ltcg_prove.py proved;
- the callee is only declared in the unit and called by its name: no body, no pointer to it, no default arguments, no
  macro, and every list of the name has the same number of entries;
- the argument in the source is a constant or a plain variable, in C also a sum, difference or product of such, so
  nothing it would do is lost;
- a callee with a C name, which doesn't say what it returns, has a declaration that shows a plain return type (c_returns), so that no hidden
  pointer counts as an argument;
- a register argument goes with it only when the reviewed table drops it too and it stands right before the parameter (then no
  argument after it moves to another register): `wanted`;
- for every call of that callee in the function, each later stack argument is one store in the same block, and moving
  it up by 8 keeps its encoding's length.
The original also keeps the stack room of all the arguments, unused ones included, where our copy only makes room for the
arguments it passes. The compiler rounds that room up to 16 bytes and puts everything else of the frame above it, so when
the count crosses such a step the copy's frame is 0x10 (or more) smaller and every local sits that much lower. room() then
moves the copy's frame up by that much. How much isn't read from the original: it is how much smaller the copy's frame is
than the unit's own, which passes all the arguments, and only where the two argument counts explain it. Where the unit's own
frame can't say, because it saves a register that holds the 0 of the arguments themselves, it is measured against a third
copy, which has the parameters as ints and passes the number FILL: that goes straight into the slots.
A displacement that needs a longer instruction then is written the way the compiler writes it: from rsp up to 0x7F, from
rbp above that when the function has it as its frame register (`lea rbp, [rsp - x]` before the frame is made), otherwise
from rsp in 32 bits. The code after it moves, with its jumps, relocations, labels and unwind records, and the padding before a
loop head is made again by the compiler's rule. All of it follows
from the copy alone; the original is only read by the compare afterwards.
Nothing else is changed: the registers and every other instruction are the compiler's own for that copy.

variant() edits the source, room() gives the frame its room back, shift() moves the stores; match.py runs them as its last attempt and labels the result.
Tests: tools/stackargs_test.py.
"""
import bisect, copy, os, re, struct, sys
import capstone
from capstone import x86
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import *
import homeslot, ltcg

# match.py runs this pass while this is True. The verifier reviewed it, and the owner left the decision to the coordinator, who
# accepted it on Dec 22, 2026.
ENABLED = True

NOT_CODE = re.compile(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'', re.S)
# an argument that does nothing when it isn't evaluated: a literal, a name, null, or a cast of one
PLAIN = re.compile(r'^(?:\(\s*[A-Za-z_][\w\s\*]*\)\s*)*[-~]?\s*\w(?:[\w\.]|->)*$')

# in C, where no operator is a function: names, numbers and members joined by + - *, with brackets, but no call, no assignment, no ++ or --
SUM = re.compile(r'^(?:[\w.\s()+*]|->|-)+$')
CALL = re.compile(r'[\w)\]]\s*\(|\+\+|--')


def plain(arg, macros=None):
    """Is `arg` an argument that does nothing when it isn't evaluated? `macros`: in a unit compiled as C, the names it defines, which
    could stand for a call."""
    return bool(PLAIN.match(arg)) or macros is not None and bool(SUM.match(arg)) and not CALL.search(arg) \
        and not set(re.findall(r'[A-Za-z_]\w*', arg)) & macros


class Refused(Exception):
    pass


def blank(text):
    """text with comments and the insides of literals replaced by spaces, offsets kept."""
    def sub(m):
        t = m.group(0)
        if t[0] == '/':
            return re.sub(r'[^\n]', ' ', t)
        return t[0] + 'x' * (len(t) - 2) + t[-1]
    return NOT_CODE.sub(sub, text)


def split_list(code, start):
    """[(begin, end)] of the comma-separated entries of the list whose '(' is at code[start], and the offset of its ')'."""
    depth, at, out = 0, start + 1, []
    for i in range(start, len(code)):
        ch = code[i]
        if ch in '([{':
            depth += 1
        elif ch in ')]}':
            depth -= 1
            if not depth:
                if code[at:i].strip():
                    out.append((at, i))
                return out, i
        elif ch == ',' and depth == 1:
            out.append((at, i))
            at = i + 1
    raise Refused('an unclosed list')


RETURNS = re.compile(r'(?:extern\s+|static\s+|__cdecl\s+|__declspec\s*\(\s*\w+\s*\)\s*)*(?:void|(?:const\s+)?(?:(?:un)?signed\s+)?(?:char|short|int|long|long\s+long|__int64)|[\w\s*]+\*)(?:\s*__cdecl)?\s*$')


def c_returns(code, name):
    """Does every declaration of `name` at file scope show that it returns nothing, a plain number or a pointer? (`code` is
    blank()ed.) A typedef's name could be a struct's, so it doesn't count."""
    depth, at, found = 0, 0, []
    for m in re.finditer(r'^[ \t]*#(?:[^\n]*\\\n)*[^\n]*|[{};]|\b%s\b(?=\s*\()' % re.escape(name), code, re.M):
        t = m.group(0)
        if t in '{}':
            depth += 1 if t == '{' else -1
        elif t == name:
            if not depth:
                found.append(bool(RETURNS.match(code[at:m.start()].strip() + ' ')))
            continue
        at = m.end()
    return bool(found) and all(found)


def variant(text, name, params, c=False, also=None, fill=None, kind='int'):
    """(the unit's source with parameters `params` (counted from 0) of the callee `name` left out of its declaration and of
    every call, the number of parameters it had). `c`: the unit is compiled as C. Raises Refused where that is not a plain edit. `also`: a pattern
    of further arguments that do nothing. With `fill` the parameters stay: each is declared a `kind` (an int) and passed that number."""
    code = blank(text)
    macros = set(re.findall(r'^[ \t]*#[ \t]*define[ \t]+(\w+)', code, re.M)) if c else None
    edits, counts, declared, called = [], set(), 0, 0
    for m in re.finditer(r'\b%s\b' % re.escape(name), code):
        rest = re.match(r'\s*\(', code[m.end():])
        if not rest:
            raise Refused('%s is used without a call' % name)
        line = code[code.rfind('\n', 0, m.start()) + 1:m.start()]
        if line.lstrip().startswith('#'):
            raise Refused('%s is used in a macro' % name)
        items, close = split_list(code, m.end() + rest.end() - 1)
        entries = [code[a:b].strip() for a, b in items]
        if any(re.search(r'<[^<>]*$', e) for e in entries[:-1]):
            raise Refused('a template list among the arguments of %s' % name)
        counts.add(len(entries))
        if len(entries) <= max(params) or '...' in entries:
            raise Refused('%s has %d entries' % (name, len(entries)))
        after = re.match(r'\s*(\{|:|;|const\b|noexcept\b)?', code[close + 1:]).group(1)
        # a declaration has a type before the name; a call has an operator, a bracket, return or nothing
        before = code[max(code.rfind(c, 0, m.start()) for c in ';{}#') + 1:m.start()].strip()
        declares = bool(re.search(r'(?:[\w\*&]|(?<!-)>)\s*$', before)) and not re.search(r'(?:\breturn|\belse|\bdo|\bcase|\bthrow)\s*$', before) \
            and '(' not in re.sub(r'\([^()]*\)', '', before) and '=' not in before
        if declares:
            declared += 1
            if after == '{' or after == ':':
                raise Refused('%s has a body in this unit' % name)
            if any('=' in e for e in entries):
                raise Refused('%s has a default argument' % name)
        else:
            called += 1
            for p in params:
                if not plain(entries[p], macros) and not (also and also.match(entries[p])):
                    raise Refused('argument %d of %s is "%s": more than a constant or a name' % (p, name, entries[p]))
        a, b = items[0][0], items[-1][1]
        if fill is None:
            kept = ','.join(text[x:y] for p, (x, y) in enumerate(items) if p not in params)
        else:
            kept = ','.join(text[x:y] if p not in params else ' ' + kind if declares else ' %s' % fill for p, (x, y) in enumerate(items))
        # line breaks stay, so the markers after the lists keep their lines
        edits.append((a, b, kept + '\n' * (text.count('\n', a, b) - kept.count('\n'))))
    if not declared or not called or len(counts) != 1:
        raise Refused('%s: %d declaration(s), %d call(s), lists of %s entries' % (name, declared, called, sorted(counts)))
    edits.sort()
    if any(x[1] > y[0] for x, y in zip(edits, edits[1:])):
        raise Refused('%s: calls inside one another' % name)
    for a, b, new in reversed(edits):
        text = text[:a] + new + text[b:]
    return text, counts.pop()


UW_SLOTS = {0: 1, 2: 1, 3: 1, 4: 2, 8: 2, 10: 1}


def _span(obj, fsym):
    later = [s['value'] for s in obj.symbols.values() if s['sec'] == fsym['sec'] and s['type'] == 0x20 and s['value'] > fsym['value']]
    return fsym['value'], min(later) if later else len(obj.sections[fsym['sec'] - 1]['data'])


def _frame(obj, fsym):
    """([instructions], [stack depth before each], the registers pushed, the bytes `sub rsp` takes) of a function whose
    frame is pushes and one `sub rsp, constant`, with nothing below rsp and no frame register."""
    start, end = _span(obj, fsym)
    insns = list(ltcg._md().disasm(bytes(obj.sections[fsym['sec'] - 1]['data'][start:end]), start))
    if not insns or insns[-1].address + insns[-1].size != end:
        raise Refused('the function does not disassemble')
    depths, frame = homeslot._depths(insns)
    subs = [(k, i) for k, i in enumerate(insns) if i.id == x86.X86_INS_SUB and i.operands[0].type == x86.X86_OP_REG
            and i.operands[0].reg == x86.X86_REG_RSP]
    if len(subs) != 1 or subs[0][1].operands[1].type != x86.X86_OP_IMM:
        raise Refused('no single fixed frame')
    k, sub = subs[0]
    pushed = [i.op_str for i in insns[:k] if i.id == x86.X86_INS_PUSH]
    if any(i.id == x86.X86_INS_PUSH for i in insns[k:]):
        raise Refused('a push after the frame is made')
    return insns, depths, pushed, sub.operands[1].imm


def _up16(n):
    return (n + 15) & ~15


def _writes_rbp(ins):
    return any(ins.reg_name(r) in ('rbp', 'ebp', 'bp', 'bpl') for r in ins.regs_access()[1])


def _rbp(insns, depths, full, frame):
    """rbp - rsp in the body where rbp is the frame register, set once by `lea rbp, [rsp - x]` right before `sub rsp`; None
    where rbp isn't one. Raises Refused where it is one in another way."""
    def from_rsp(i):
        o = i.operands
        return i.id == x86.X86_INS_LEA and o[0].reg == x86.X86_REG_RBP and (o[1].mem.base in homeslot.RSP or o[1].mem.index in homeslot.RSP) \
            or i.id == x86.X86_INS_MOV and o[0].type == o[1].type == x86.X86_OP_REG and o[0].reg == x86.X86_REG_RBP and o[1].reg in homeslot.RSP
    made = [k for k, i in enumerate(insns) if from_rsp(i)]
    if not made:
        return None
    k, m = made[0], insns[made[0]].operands[1]
    if len(made) != 1 or m.type != x86.X86_OP_MEM or m.mem.base != x86.X86_REG_RSP or m.mem.index or depths[k:k + 2] != [full - frame] * 2 \
            or insns[k + 1].id != x86.X86_INS_SUB \
            or any(_writes_rbp(i) for n, i in enumerate(insns) if n != k and i.id not in (x86.X86_INS_PUSH, x86.X86_INS_POP)):
        raise Refused('a frame register')
    return frame + m.mem.disp


def _reach(ins, at, rb):
    """The bytes of `ins` with its stack operand `at` bytes above rsp, written the way the compiler writes it."""
    b, m = bytes(ins.bytes), ins.modrm_offset
    mode, reg, rm = b[m] >> 6, b[m] >> 3 & 7, b[m] & 7
    sib = b[m + 1] if rm == 4 else None
    if mode == 3 or mode == 0 and (rm == 5 or sib is not None and sib & 7 == 5):
        raise Refused('the operand at +%#x has no base' % ins.address)
    tail = b[m + 1 + (sib is not None) + {0: 0, 1: 1, 2: 4}[mode]:]
    mem = next(o for o in ins.operands if o.type == x86.X86_OP_MEM).mem
    if rb is not None and at > 0x7F and (mem.base == x86.X86_REG_RBP or mem.disp <= 0x7F):  # a saved register stays on rsp
        d = at - rb
        w = 1 if -0x80 <= d <= 0x7F else 2
        mid = bytes([w << 6 | reg << 3 | 4, sib & 0xF8 | 5]) if mem.index else bytes([w << 6 | reg << 3 | 5])
    else:
        d = at
        w = 1 if at <= 0x7F else 2
        mid = bytes([w << 6 | reg << 3 | 4, (sib & 0xF8 if mem.index else 0x20) | 4])
    return b[:m] + mid + struct.pack('<b' if w == 1 else '<i', d) + tail


def room(unit, usym, new, nsym, most, fewest):
    """(a copy of `new`, bytes) with the frame of `nsym` made larger by the stack room of the arguments left out, or
    (new, 0) where they take none. `unit` is the object that passes every argument; `most` and `fewest` are the largest
    argument counts of the edited callees with and without the parameters left out."""
    _, _, upush, uframe = _frame(unit, usym)
    insns, depths, pushed, frame = _frame(new, nsym)
    had, least = _up16(8 * max(most, 4)), _up16(8 * max(fewest, 4))
    delta = uframe - frame
    if not delta:
        return new, 0
    if pushed != upush:
        raise Refused('the copy pushes other registers')
    area = had - delta                                  # the copy's room for arguments; its locals start here
    if delta < 0 or delta % 16 or area < least:
        raise Refused('the copy\'s frame is %#x bytes smaller, its arguments explain at most %#x' % (delta, had - least))
    full = frame + 8 * len(pushed)
    rb = _rbp(insns, depths, full, frame)
    start, end = _span(new, nsym)
    top, repl = 0x20, {}
    for ins, depth in zip(insns, depths):
        ops = ins.operands
        mem = [o for o in ops if o.type == x86.X86_OP_MEM and (o.mem.base in homeslot.RSP or o.mem.index in homeslot.RSP
                                                               or rb is not None and x86.X86_REG_RBP in (o.mem.base, o.mem.index))]
        reg = [o for o in ops if o.type == x86.X86_OP_REG and o.reg in homeslot.RSP]
        where = '+%#x' % (ins.address - start)
        if ins.id in (x86.X86_INS_SUB, x86.X86_INS_ADD) and reg:
            if ops[1].type != x86.X86_OP_IMM or ops[1].imm != frame or depth != (full if ins.id == x86.X86_INS_ADD else full - frame):
                raise Refused('another change of rsp at %s' % where)
            v, op = frame + delta, 0xEC if ins.id == x86.X86_INS_SUB else 0xC4
            repl[ins.address] = bytes([0x48, 0x83, op, v]) if v <= 0x7F else bytes([0x48, 0x81, op]) + struct.pack('<i', v)
            continue
        if rb is not None and depth == full - frame and ins.id == x86.X86_INS_LEA and ops[0].reg == x86.X86_REG_RBP:
            v = ops[1].mem.disp - delta                 # rbp stays where it is above rsp
            repl[ins.address] = b'\x48\x8D\x6C\x24' + struct.pack('<b', v) if v >= -0x80 else b'\x48\x8D\xAC\x24' + struct.pack('<i', v)
            continue
        if depth != full:
            continue                                    # before the frame is made or after it is gone: unchanged
        if rb is not None and any(o.type == x86.X86_OP_REG and ins.reg_name(o.reg) in ('rbp', 'ebp', 'bp', 'bpl') for o in ops):
            raise Refused('rbp is copied at %s' % where)
        if reg and not (ins.id == x86.X86_INS_XOR and ops[0].reg not in homeslot.RSP) \
                and not (ins.id == x86.X86_INS_MOV and ops[0].reg == x86.X86_REG_RSP and ops[1].type == x86.X86_OP_REG and ops[1].reg == x86.X86_REG_R11):
            raise Refused('rsp is copied at %s' % where)
        for o in mem:
            if o.mem.base != x86.X86_REG_RSP and (rb is None or o.mem.base != x86.X86_REG_RBP) \
                    or o.mem.index in homeslot.RSP or rb is not None and o.mem.index == x86.X86_REG_RBP:
                raise Refused('an address from rsp at %s' % where)
            at = o.mem.disp + (rb if o.mem.base == x86.X86_REG_RBP else 0)
            if at >= area:
                repl[ins.address] = _reach(ins, at + delta, rb)
            elif at < 0x20 or o.mem.index or at + o.size > area or ins.id == x86.X86_INS_LEA or o is not ops[0] or not o.access & capstone.CS_AC_WRITE:
                raise Refused('the access at %s is not a plain store of an argument' % where)
            else:
                top = max(top, at + 8)
    if _up16(top) != area:
        raise Refused('the arguments of the copy fill %#x bytes, not %#x' % (_up16(top), area))
    out = _rewrite(new, nsym, insns, repl)
    osym = out.symbols[nsym['idx']]
    start, end = _span(out, osym)
    _unwind_room(out, osym, start, end, frame, area, delta)
    return out, delta


def _rewrite(obj, fsym, insns, repl):
    """A copy of `obj` with the instructions at the addresses in `repl` replaced. Where a length changes, the code behind
    it moves, and with it the relocations, the labels, the .pdata entries and the unwind codes; a jump is short where it
    reaches, as the compiler makes it, and the padding before a loop head is made again by the compiler's rule
    (ltcg._pad_bytes)."""
    sec = obj.sections[fsym['sec'] - 1]
    data, (start, end) = sec['data'], _span(obj, fsym)
    out = copy.copy(obj)
    out.sections = [dict(s) for s in obj.sections]
    out.symbols = {k: dict(s) for k, s in obj.symbols.items()}
    sizes = {i.address: i.size for i in insns}
    if all(len(b) == sizes[a] for a, b in repl.items()):
        d = bytearray(data)
        for a, b in repl.items():
            d[a:a + len(b)] = b
        out.sections[fsym['sec'] - 1]['data'] = bytes(d)
        return out
    rel_at = {off for off, _, _ in sec['relocs']}
    if any(start <= off < end and kind in ('ADDR32NB', 'ADDR64') for off, _, kind in sec['relocs']):
        raise Refused('a jump table behind code that moves')
    code, jumps = {}, {}
    for i in insns:
        if i.address in repl:
            code[i.address] = repl[i.address]
        elif i.group(capstone.CS_GRP_JUMP) and i.operands[0].type == x86.X86_OP_IMM \
                and not any(o in rel_at for o in range(i.address, i.address + i.size)):
            if i.operands[0].imm not in sizes or i.bytes[0] not in (0xE9, 0xEB) and not 0x70 <= i.bytes[0] <= 0x7F \
                    and not (i.bytes[0] == 0x0F and 0x80 <= i.bytes[1] <= 0x8F):
                raise Refused('another kind of jump at +%#x' % (i.address - start))
            jumps[i.address] = (i.operands[0].imm, None if i.bytes[0] in (0xE9, 0xEB) else i.bytes[i.size == 6] & 15)
        else:
            code[i.address] = bytes(i.bytes)
    # the padding before a loop head (or another aligned jump target) is the compiler's: made again where it moves
    starts, heads, pads = [i.address for i in insns], {t for a, (t, _) in jumps.items() if t <= a}, {}
    for k, i in enumerate(insns):
        if i.address % 16 == 0 and any(t == i.address for t, _ in jumps.values()):
            j = k
            while j and ltcg._is_nop(insns[j - 1]):
                j -= 1
            if j < k and not any(starts[n] in rel_at for n in range(j, k)):
                pads[starts[j]] = (ltcg._lead(insns[k:k + 16]) if i.address in heads else 0)
                for n in range(j, k):
                    code[starts[n]] = b''
    far = set()
    while True:                                         # all short, then the ones that don't reach get longer, until all do
        pos, at = {}, start
        for i in insns:
            a = pos[i.address] = at
            if i.address in pads:
                code[i.address] = ltcg.NOPS_FOR(ltcg._pad_bytes(a, 16, pads[i.address]))
            at += len(code[i.address]) if i.address in code else 2 if i.address not in far else 5 if jumps[i.address][1] is None else 6
        pos[end] = at
        more = {a for a, (t, _) in jumps.items() if a not in far and not -0x80 <= pos[t] - pos[a] - 2 <= 0x7F}
        if not more:
            break
        far |= more
    new_code = bytearray(data[:start])
    for i in insns:
        a = i.address
        if a in code:
            new_code += code[a]
            continue
        t, cc = jumps[a]
        if a not in far:
            new_code += bytes([0xEB if cc is None else 0x70 | cc]) + struct.pack('<b', pos[t] - pos[a] - 2)
        elif cc is None:
            new_code += b'\xE9' + struct.pack('<i', pos[t] - pos[a] - 5)
        else:
            new_code += bytes([0x0F, 0x80 | cc]) + struct.pack('<i', pos[t] - pos[a] - 6)
    new_code += data[end:]
    order = sorted(sizes)

    def new(off):
        if off < start:
            return off
        if off >= end:
            return off - end + pos[end]
        a = order[bisect.bisect_right(order, off) - 1]
        # in a changed instruction only what follows the displacement can be pointed at: counted from its end
        return pos[a] + len(code[a]) - (a + sizes[a] - off) if a in repl and off != a else pos[a] + off - a

    own = out.sections[fsym['sec'] - 1]
    own['data'] = bytes(new_code)
    own['relocs'] = [(new(off), idx, kind) for off, idx, kind in sec['relocs']]
    for s in out.symbols.values():
        if s['sec'] == fsym['sec'] and s['value'] >= start:
            s['value'] = new(s['value'])
    # references from other sections into this one (.pdata, scope tables): the addend sits in the field
    for si, sx in enumerate(out.sections):
        if si == fsym['sec'] - 1:
            continue
        d = bytearray(sx['data'])
        for off, idx, kind in sx['relocs']:
            t = obj.symbols[idx]
            if t['sec'] != fsym['sec'] or kind not in ('ADDR32NB', 'ADDR64', 'REL32'):
                continue
            f = '<q' if kind == 'ADDR64' else '<i'
            a = struct.unpack_from(f, d, off)[0]
            struct.pack_into(f, d, off, new(t['value'] + a) - new(t['value']))
        sx['data'] = bytes(d)
    ltcg._move_unwind_codes(obj, out, fsym, end, new)
    return out


def _unwind_room(obj, fsym, start, end, frame, area, delta):
    """The unwind records of the function, for a frame `delta` bytes larger: the allocation and the offsets above `area`."""
    seen, made = set(), 0
    for s in obj.sections:
        if s['name'] != '.pdata':
            continue
        for off, idx, kind in s['relocs']:
            t = obj.symbols[idx]
            if off % 12 or t['sec'] != fsym['sec'] or not start <= t['value'] + struct.unpack_from('<i', s['data'], off)[0] < end:
                continue
            xr = [r for r in s['relocs'] if r[0] == off + 8]
            if len(xr) != 1:
                raise Refused('an unwind entry without its record')
            xsym = obj.symbols[xr[0][1]]
            xs = obj.sections[xsym['sec'] - 1]
            p = xsym['value'] + struct.unpack_from('<i', s['data'], off + 8)[0]
            if (xsym['sec'], p) in seen:
                raise Refused('two unwind entries share a record')
            seen.add((xsym['sec'], p))
            d = bytearray(xs['data'])
            flags, count, i = d[p] >> 3, d[p + 2], 0
            if d[p + 3]:
                raise Refused('a frame register')
            while i < count:
                at = p + 4 + 2 * i
                op, info = d[at + 1] & 15, d[at + 1] >> 4
                if op == 2:                             # a small allocation: 8 * info + 8
                    if 8 * info + 8 != frame:
                        raise Refused('the unwind record allocates something else')
                    made += 1
                    if frame + delta <= 128:
                        d[at + 1] = (frame + delta - 8) // 8 << 4 | 2
                    else:                               # a large one takes a second slot
                        if p or [r for r in xs['relocs'] if r[0] < p + 4 + 2 * count]:
                            raise Refused('the unwind record is not alone in its section')
                        behind = p + 4 + 2 * (count + count % 2)
                        codes = d[p + 4:at] + bytes([d[at], 1]) + struct.pack('<H', (frame + delta) // 8) + d[at + 2:p + 4 + 2 * count]
                        count += 1
                        more = p + 4 + 2 * (count + count % 2) - behind
                        d = d[:p + 2] + bytes([count, d[p + 3]]) + codes + bytes(2 * (count % 2)) + d[behind:]
                        xs['relocs'] = [(r[0] + more if r[0] >= behind else r[0],) + tuple(r[1:]) for r in xs['relocs']]
                        op = 1
                elif op == 1:
                    if info or 8 * struct.unpack_from('<H', d, at + 2)[0] != frame:
                        raise Refused('the unwind record allocates something else')
                    struct.pack_into('<H', d, at + 2, (frame + delta) // 8)
                    made += 1
                elif op in (4, 8):                      # a register saved at an offset
                    unit = 8 if op == 4 else 16
                    v = unit * struct.unpack_from('<H', d, at + 2)[0]
                    if v < area:
                        raise Refused('a register saved among the arguments')
                    struct.pack_into('<H', d, at + 2, (v + delta) // unit)
                elif op != 0:
                    raise Refused('an unwind code of kind %d' % op)
                i += 2 if op == 1 else UW_SLOTS[op]
            if flags != 4 and flags:                    # 4: a chained record, for registers saved further on
                # only the stack cookie's handler, whose data is the cookie's offset
                q = p + 4 + 2 * (count + count % 2)
                h = [obj.symbols[r[1]]['name'] for r in xs['relocs'] if r[0] == q]
                if h != ['__GSHandlerCheck'] or len(d) != q + 8:
                    raise Refused('an exception handler other than the cookie\'s')
                v = struct.unpack_from('<I', d, q + 4)[0]
                if v & 7 or v < area:
                    raise Refused('the cookie\'s record is of another kind')
                struct.pack_into('<I', d, q + 4, v + delta)
            xs['data'] = bytes(d)
    if made != 1:
        raise Refused('%d unwind codes for the frame' % made)


def shift(obj, fsym, marker_for, callee, params, count):
    """(a copy of obj, notes): in the function `fsym` of the edited copy, the stack arguments of every call of `callee`
    that stood after a parameter left out go back to the slot they have in the original. `count` is the number of
    arguments the callee takes in the original."""
    sec = obj.sections[fsym['sec'] - 1]
    data = bytearray(sec['data'])
    rel = {off: idx for off, idx, kind in sec['relocs'] if kind.startswith('REL32')}
    later = [s['value'] for s in obj.symbols.values() if s['sec'] == fsym['sec'] and s['type'] == 0x20 and s['value'] > fsym['value']]
    end = min(later) if later else len(data)
    insns = list(ltcg._md().disasm(bytes(data[fsym['value']:end]), fsym['value']))
    starts = {i.operands[0].imm for i in insns if i.group(capstone.CS_GRP_JUMP) and i.operands and i.operands[0].type == x86.X86_OP_IMM
              and not any(o in rel for o in range(i.address, i.address + i.size))}
    left = [p for p in range(count) if p not in params]         # position in the copy -> position in the original
    notes, moved = [], {}
    for k, ins in enumerate(insns):
        idx = rel.get(ins.address + 1) if ins.size == 5 else None
        if idx is None or marker_for(obj.symbols[idx]) != callee:
            continue
        if ins.mnemonic != 'call':
            raise Refused('a tail call')
        for q in range(len(left) - 1, 3, -1):
            if left[q] == q:
                continue
            j = ltcg.setups_before(insns, k, q, starts)
            if j is None:
                raise Refused('no single store of argument %d before the call at +%#x' % (left[q], ins.address - fsym['value']))
            st = insns[j]
            if st.address in moved:
                raise Refused('a store shared by two calls')
            to = 0x20 + 8 * (left[q] - 4)
            if st.disp_size != 1 or to > 0x7F:
                raise Refused('the store at +%#x cannot be moved in place' % (st.address - fsym['value']))
            moved[st.address] = (st.address + st.disp_offset, to, left[q])
        notes.append('+%#x' % (ins.address - fsym['value']))
    if not notes:
        raise Refused('no call of the callee in the function')
    for off, to, _ in moved.values():
        data[off] = to
    new = copy.copy(obj)
    new.sections = [dict(s) for s in obj.sections]
    new.sections[fsym['sec'] - 1]['data'] = bytes(data)
    return new, notes


def wanted(obj, fsym, marker_for, text=''):
    """{callee: (the name the unit calls it by, its reviewed dropped stack parameters)} for the callees `fsym` calls."""
    rev = ltcg.reviewed()
    out = {}
    for off, idx, kind in obj.sections[fsym['sec'] - 1]['relocs']:
        sym = obj.symbols[idx]
        callee = marker_for(sym) if kind.startswith('REL32') else None
        params = [p for p in rev.get(callee, ()) if p >= 4]
        if not params:
            continue
        # the register arguments right before them go too when they are dropped as well: nothing after them moves
        while params[0] - 1 in rev[callee]:
            params.insert(0, params[0] - 1)
        name = undecorate_base(sym['name'])
        # a member's `this` and a returned struct's hidden pointer count as arguments but aren't in the source's list
        # (?A to ?D: plain, const, volatile, both); an extern "C" name doesn't say what is returned
        if re.match(r'\w+$', sym['name']):
            if not c_returns(blank(text), name):
                raise Refused('no declaration of %s shows a plain return type' % name)
        elif '::' in name or not sym['name'].startswith('?') or re.search(r'@@Y.\?[ABCD][UVT]', sym['name']):
            raise Refused("the source's list of %s may not count its arguments" % name)
        if out.setdefault(callee, (name, sorted(params)))[0] != name:
            raise Refused('two names for %s' % va_key(callee))
    return out


FILL = 107                                              # any number that needs no register and that nothing else shares


def _compiled(src, text, name, tag):
    """(the object of `text`, compiled beside `src`, its symbol of the function called `name`)."""
    base = os.path.splitext(os.path.basename(src))[0]
    # beside the source, so its includes and options are found as they are for the source itself
    p = os.path.join(os.path.dirname(os.path.abspath(src)), '%s.%s.%d' % (base, tag, os.getpid()))
    try:
        open(p + '.cpp', 'w').write(text)
        ok, out = compile_unit(p + '.cpp', p + '.obj')
        if not ok:
            raise Refused('the copy without the argument does not compile')
        new = Obj(p + '.obj')
    finally:
        for ext in ('.cpp', '.obj'):
            if os.path.exists(p + ext):
                os.remove(p + ext)
    fs = [s for s in new.functions() if s['name'] == name]
    if len(fs) != 1:
        raise Refused('the function has another name in the copy')
    return new, fs[0]


def attempt(src, obj, fsym, marker_for):
    """The object of the unit compiled without the dropped stack parameters of the callees `fsym` calls, their later stack
    arguments moved back up, and one record per callee and parameter for the result: (obj, its symbol of the function,
    records), or (None, None, []) when there is nothing to do."""
    text, counts = open(src, errors='replace').read(), {}
    todo = wanted(obj, fsym, marker_for, text)
    if not todo:
        return None, None, []
    for callee, (name, params) in todo.items():
        text, counts[callee] = variant(text, name, params, unit_language(src) == 'c')
    new, fs = _compiled(src, text, fsym['name'], 'stackargs')
    recs, larger = [], 0
    most, fewest = max(counts.values()), max(counts[c] - len(p) for c, (_, p) in todo.items())
    try:
        new, larger = room(obj, fsym, new, fs, most, fewest)
    except Refused:
        # the unit's own frame may hold something for the arguments themselves, such as a register that keeps their 0: measured
        # once more against a copy that passes a number instead, which goes straight into its slot
        try:
            text = open(src, errors='replace').read()
            for callee, (name, params) in todo.items():
                text, _ = variant(text, name, params, unit_language(src) == 'c', fill=FILL)
            whole, ws = _compiled(src, text, fsym['name'], 'stackroom')
            new, larger = room(whole, ws, new, fs, most, fewest)
        except Refused:
            pass                                        # compared with the frame the compiler gave the copy
    kept = '; its frame keeps the room of the arguments left out (%#x bytes)' % larger if larger else ''
    for callee, (name, params) in todo.items():
        new, calls = shift(new, new.symbols[fs['idx']], marker_for, callee, params, counts[callee])
        recs += [dict(at=', '.join(calls), callee=va_key(callee), name=name, argument=p + 1, stack=True,
                      removed='nothing: the call was compiled without this stack argument' + kept, bytes='') for p in params]
    return new, new.symbols[fs['idx']], recs
