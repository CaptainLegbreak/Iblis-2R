#!/usr/bin/env python3
"""Which caller home slot a saved register goes into: the matcher's tolerance for one more effect of D2R's build.

Owner-approved 2026-12-20. MSVC saves a callee-saved register it needs (rbx, rbp, rsi, rdi, r12 to r15) with a plain
`mov [rsp+d], reg` into one of the four 8-byte home slots the caller reserves above the return address, and loads it
back the same way before returning. In the retail exe (built with /GL, /LTCG and profile-guided optimisation) the
slot chosen for a given register often differs from the slot a unit compiled on its own picks: the original may
leave rcx's home empty and use rdx's and r8's, or the other way round. No source change moves it (the "home-slot
order" family in docs/MATCHING_LESSONS.md). The code is otherwise the same instruction for instruction.

normalise() accepts exactly that and nothing more. On a copy of the object it moves our saves and restores to the
original's slots when all of this holds:

  * ours and the original have the same length and disassemble to the same instructions at the same offsets;
  * every byte that differs (outside relocated fields) is the displacement of a `mov qword [rsp+d], reg` or
    `mov reg, qword [rsp+d]` whose register is callee-saved and the same on both sides, with no index register;
  * that displacement is a home slot on both sides (8, 16, 24 or 32 bytes above the return address, counting the
    pushes and `sub rsp` the function has made at that point), and the fixed frame after the prolog is the same size;
  * each such register goes to one slot on our side and one slot on the original's, the pairing is one to one, and
    every other access to a slot of the pairing is a save or restore of its register;
  * no other instruction on either side touches any byte of a slot the pairing involves.

A local or temporary the compiler keeps in a home slot moves the same way (0x1407E8220: a string temporary in r8's home,
ours in rdx's). When the differing instructions are not saves or restores, normalise() accepts them instead if every
rsp access to a home slot, on every instruction of the function, follows one one-to-one renaming of whole slots (the
offset inside a slot unchanged; an access that reaches into a second slot renames that one too, to the next one), no slot that moves holds a callee-saved register, and nothing else differs. Home slots hold nothing at entry, so such a renaming cannot change what the function does.
A slot holds a callee-saved register when an unwind record of either side, chained parts included, says so, or when either
side stores a callee-saved register there that its own records don't list as pushed. A pushed register's caller value is on
the stack already, so a `mov [rsp+d], rbx` after that is an ordinary local (0x1407E32A0). If a record is missing or not
understood, every store of a callee-saved register counts.

A function with no frame at all has its home slots at [rsp+8] to [rsp+0x20] throughout, and the same checks apply to it with
a frame of 0. On both sides it must never move or copy rsp, make no call, reach the stack only through [rsp+d] above the
return address, and have one unwind record that holds nothing but register saves. A function that never moves rsp but fails
any of that is refused.

When saved registers and locals change places with each other (a local in rdx's home and rbx in r8's, the original the other
way round), neither rule above is enough. joint() then accepts one renaming of whole slots for both at once:

  * the instructions, their sizes and the frame are the same, and every differing byte is in the displacement of an access
    to a home slot through rsp, through rbp where `lea rbp, [rsp+x]` in the prologue made it the frame register, or through
    a copy of rsp the function makes for its prologue or epilogue (`mov rax, rsp`, `lea r11, [rsp+x]`);
  * all accesses of the function to home slots follow one one-to-one renaming, and all other stack accesses are the same;
  * both sides' unwind records, chained parts included, are understood. They save the same registers in home slots, each in the
    slot the renaming gives, and nothing but whole saves and restores of that register touches its slot on either side;
  * a local may also go to the home of an argument on the stack (slot 5 and up) that the function never uses, as in the
    PopcornFX factories (0x140FC7340): the source's definition declares that parameter, our code never touches its slot, and
    the original writes it before it reads it or gives its address to a call.

It then rewrites those displacements and the matching UWOP_SAVE_NONVOL offsets in our unwind info, and match.py
compares again. Nothing else in the function, its relocations or its unwind info is relaxed. match.py tries it only
after a plain compare, the LTCG and the PGO passes have failed, and records what it changed in the result.
"""
import copy, os, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import *
import capstone
from capstone import x86

CALLEE_SAVED = {x86.X86_REG_RBX: 3, x86.X86_REG_RBP: 5, x86.X86_REG_RSI: 6, x86.X86_REG_RDI: 7,
                x86.X86_REG_R12: 12, x86.X86_REG_R13: 13, x86.X86_REG_R14: 14, x86.X86_REG_R15: 15}
HOME = (8, 16, 24, 32)


def _md():
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
    md.detail = True
    return md


def _rsp_mem(ins):
    """The rsp displacement of an instruction's memory operand based on rsp with no index, else None."""
    for op in ins.operands:
        if op.type == x86.X86_OP_MEM and op.mem.base == x86.X86_REG_RSP and op.mem.index == 0:
            return op.mem.disp
    return None


def _slots(ins, home):
    """The 8-byte slots an rsp access starting `home` bytes above the return address touches (1 to 4 are the home slots, 5 is
    the fifth argument). `lea` only takes an address: it counts as the slot it points into."""
    size = 1 if ins.id == x86.X86_INS_LEA else max(op.size for op in ins.operands
                                                   if op.type == x86.X86_OP_MEM and op.mem.base == x86.X86_REG_RSP)
    return range(home // 8, (home + max(size, 1) - 1) // 8 + 1)


def _save_restore(ins):
    """(register, displacement) for `mov qword [rsp+d], reg` or `mov reg, qword [rsp+d]` with a callee-saved reg."""
    if ins.id != x86.X86_INS_MOV or len(ins.operands) != 2:
        return None
    a, b = ins.operands
    if a.type == x86.X86_OP_MEM and b.type == x86.X86_OP_REG:
        mem, reg = a, b.reg
    elif a.type == x86.X86_OP_REG and b.type == x86.X86_OP_MEM:
        mem, reg = b, a.reg
    else:
        return None
    if mem.size != 8 or mem.mem.base != x86.X86_REG_RSP or mem.mem.index != 0 or reg not in CALLEE_SAVED:
        return None
    return reg, mem.mem.disp


def _depths(insns):
    """The stack depth (bytes below the return address) before each instruction, and the fixed frame size after the
    prolog. Depth resets to the frame size after a return or a jump out of the straight line (each epilogue)."""
    depth, frame, out = 0, None, []
    for ins in insns:
        out.append(depth)
        b = bytes(ins.bytes)
        if ins.id == x86.X86_INS_PUSH:
            depth += 8
        elif ins.id == x86.X86_INS_POP:
            depth -= 8
        elif ins.id in (x86.X86_INS_SUB, x86.X86_INS_ADD) and len(ins.operands) == 2 \
                and ins.operands[0].type == x86.X86_OP_REG and ins.operands[0].reg == x86.X86_REG_RSP \
                and ins.operands[1].type == x86.X86_OP_IMM:
            depth += ins.operands[1].imm if ins.id == x86.X86_INS_SUB else -ins.operands[1].imm
            if ins.id == x86.X86_INS_SUB and frame is None:
                frame = depth
        elif ins.id == x86.X86_INS_RET or (ins.id == x86.X86_INS_JMP and b[0] in (0xE9, 0xFF) and frame is not None):
            depth = frame if frame is not None else 0
    return out, frame


def _still(insns):
    """Whether rsp keeps its value up to each `ret` and is used only as [rsp+d] above the return address. So every access to
    the stack is one that the checks below see. No call, push, pop, lea or copy of rsp passes."""
    for ins in insns:
        if ins.id == x86.X86_INS_RET and not ins.operands:
            continue
        if ins.group(capstone.CS_GRP_CALL) or ins.id == x86.X86_INS_LEA and _uses_rsp(ins):
            return False
        read, written = ins.regs_access()
        if any(r in RSP for r in written):
            return False
        mem = [op for op in ins.operands if op.type == x86.X86_OP_MEM and op.mem.base == x86.X86_REG_RSP]
        if not mem:
            if _uses_rsp(ins) or any(r in RSP for r in read):
                return False
            continue
        if len(mem) != 1 or mem[0].mem.index != 0 or any(op.type == x86.X86_OP_REG and op.reg in RSP for op in ins.operands):
            return False
        if mem[0].mem.disp < 8:
            return False
    return True


RSP = {x86.X86_REG_RSP, x86.X86_REG_ESP, x86.X86_REG_SP, x86.X86_REG_SPL}


def _uses_rsp(ins):
    return any(op.type == x86.X86_OP_REG and op.reg in RSP or op.type == x86.X86_OP_MEM and (op.mem.base in RSP or op.mem.index in RSP)
               for op in ins.operands)


def _only_saves(info):
    """Whether a raw unwind record holds nothing but UWOP_SAVE_NONVOL codes: no push, allocation, frame register,
    handler or chained parent."""
    if len(info) < 4 or info[0] != 1 or info[3] or info[2] % 2 or len(info) < 4 + 2 * info[2]:
        return False   # info[0]: version 1 with no flags; info[3]: the frame register
    return all(info[5 + 2 * i] & 15 == 4 for i in range(0, info[2], 2))


def _frameless(obj, fsym, start, end, img, va, ours, orig):
    """Whether neither side has any stack frame, so that a home slot's displacement is the same at every instruction."""
    if not _still(ours) or not _still(orig):
        return False
    chain = img.unwind_chain(va - BASE)
    if len(chain) != 1 or chain[0][0] != va - BASE:
        return False
    raw = img.read(chain[0][2], 4)
    if not _only_saves(img.read(chain[0][2], 4 + 2 * raw[2])):
        return False
    seen = 0
    for s in obj.sections:
        if s['name'] != '.pdata':
            continue
        for off, idx, kind in s['relocs']:
            t = obj.symbols[idx]
            if off % 12 or t['sec'] != fsym['sec'] or not start <= t['value'] + struct.unpack_from('<i', s['data'], off)[0] < end:
                continue
            xr = [r for r in s['relocs'] if r[0] == off + 8]
            if len(xr) != 1:
                return False
            xsym = obj.symbols[xr[0][1]]
            p0 = xsym['value'] + struct.unpack_from('<i', s['data'], off + 8)[0]
            if not _only_saves(obj.sections[xsym['sec'] - 1]['data'][p0:]):
                return False
            seen += 1
    return seen == 1


def _our_records(obj, fsym, start, end):
    """Our object's raw unwind records for the function, the root first, or None if they don't cover it end to end."""
    parts = []
    for s in obj.sections:
        if s['name'] != '.pdata':
            continue
        rel = {r[0]: obj.symbols[r[1]] for r in s['relocs']}
        for off in range(0, len(s['data']) - 11, 12):
            t = [rel.get(off + k) for k in (0, 4, 8)]
            if None in t or t[0]['sec'] != fsym['sec']:
                continue
            at = [x['value'] + struct.unpack_from('<i', s['data'], off + 4 * k)[0] for k, x in enumerate(t)]
            if start <= at[0] < end:
                if t[1]['sec'] != fsym['sec'] or t[2]['sec'] < 1:
                    return None
                parts.append((at[0], at[1], obj.sections[t[2]['sec'] - 1]['data'][at[2]:]))
    parts.sort(key=lambda p: p[0])
    if [p[0] for p in parts] + [end] != [start] + [p[1] for p in parts]:
        return None
    return [p[2] for p in parts]


def _saves(records, frame):
    """({registers pushed}, {slots a register is saved in}) from a function's raw unwind records, the root first, with
    `frame` bytes below the return address. None if there is no record or anything in one is not understood."""
    pushed, slots, depth = set(), set(), 0
    for k, u in enumerate(records or ()):
        if len(u) < 4 or u[0] & 7 != 1 or bool(u[0] >> 3 & 4) != (k > 0) or len(u) < 4 + 2 * u[2]:
            return None   # version 1 only; the root has no parent and every other record has one
        i = 0
        while i < u[2]:
            op, info = u[5 + 2 * i] & 15, u[5 + 2 * i] >> 4
            size = {0: 1, 1: 3 if info else 2, 2: 1, 3: 1, 4: 2, 5: 3, 8: 2, 9: 3}.get(op)
            if size is None or i + size > u[2] or (k and op < 4):   # a chained part only saves registers
                return None
            at = 6 + 2 * i
            word = struct.unpack_from('<H', u, at)[0] if size == 2 else struct.unpack_from('<I', u, at)[0] if size == 3 else 0
            if op == 0:
                pushed.add(info)
                depth += 8
            elif op == 1:
                depth += word if info else 8 * word
            elif op == 2:
                depth += 8 * info + 8
            elif op != 3:
                first = (word * {4: 8, 5: 1, 8: 16, 9: 1}[op] - frame) // 8
                slots.update((first, first + 1) if op > 5 else (first,))
            i += size
    return (pushed, slots) if records and depth == frame else None


def _locals(ours, orig, od, rd, containing, known=(None, None)):
    """The slot renaming {our slot: original's} when only locals in home slots moved, or (None, reason). `known` is what
    _saves() says for each side."""
    ren = {}
    named, pushed = (known[0][1] | known[1][1], (known[0][0], known[1][0])) if all(known) else (set(), ((), ()))
    saves = [named | {(_rsp_mem(i) - d) // 8 for i, d in zip(insns, depth) if _save_restore(i) and i.operands[0].type == x86.X86_OP_MEM
                      and CALLEE_SAVED[_save_restore(i)[0]] not in push}
             for insns, depth, push in ((ours, od, pushed[0]), (orig, rd, pushed[1]))]
    for k, (a, b) in enumerate(zip(ours, orig)):
        da, db = _rsp_mem(a), _rsp_mem(b)
        if (da is None) != (db is None):
            return None, 'an rsp access on one side only'
        if da is None:
            if k in containing:
                return None, 'a differing instruction does not use a home slot'
            continue
        ho, hr = da - od[k], db - rd[k]
        so, sr = _slots(a, ho), _slots(b, hr)
        home = any(1 <= s <= 4 for s in so), any(1 <= s <= 4 for s in sr)
        if home[0] != home[1] or (not home[0] and ho != hr):
            return None, 'a displacement is not a home slot on both sides'
        if not home[0]:
            if k in containing:
                return None, 'a differing instruction does not use a home slot'
            continue
        if ho % 8 != hr % 8 or len(so) != len(sr) or any(ren.setdefault(x, y) != y for x, y in zip(so, sr)):
            return None, 'the home slots are not renamed one for one'
        if k in containing:
            if any(s in saves[0] for s in so) or any(s in saves[1] for s in sr):
                return None, 'a differing instruction uses a slot that holds a callee-saved register'
            if not a.disp_size or (a.disp_offset, a.disp_size) != (b.disp_offset, b.disp_size) or any(
                    not a.address + a.disp_offset <= i < a.address + a.disp_offset + a.disp_size for i in containing[k]):
                return None, 'bytes other than the displacement differ'
    if len(set(ren.values())) != len(ren) or any(x != y and not (1 <= x <= 4 and 1 <= y <= 4) for x, y in ren.items()):
        return None, 'the slot renaming is not one to one'
    return ren, ''


class Refused(Exception):
    pass


VOLATILE = {x86.X86_REG_RAX, x86.X86_REG_RCX, x86.X86_REG_RDX, x86.X86_REG_R8, x86.X86_REG_R9, x86.X86_REG_R10, x86.X86_REG_R11}


def _accesses(insns):
    """For each instruction its stack access as (bytes above the return address, size, 'read' | 'write' | 'lea'), or None.
    Follows rsp and the registers that hold an address made from it by `mov reg, rsp`, or by `lea` into rbp or r11. Raises
    Refused where an address from the stack is used in any other way."""
    out = []
    targets = {i.operands[0].imm for i in insns if i.group(capstone.CS_GRP_JUMP) and i.operands and i.operands[0].type == x86.X86_OP_IMM}
    base, lost, frame, kept = {x86.X86_REG_RSP: 0}, set(), None, None     # register -> its address, in bytes above the return address
    for ins in insns:
        where, ops = 'at +%#x' % ins.address, ins.operands
        if ins.address in targets:                       # another path may come here with something else in the register
            for g in [g for g in base if g in VOLATILE]:
                del base[g]
                lost.add(g)
        mem = [o for o in ops if o.type == x86.X86_OP_MEM and (o.mem.base in base or o.mem.index in base)]
        if any(o.type == x86.X86_OP_MEM and (o.mem.base in lost or o.mem.index in lost) for o in ops):
            raise Refused('a stack address that may come from another path is used %s' % where)
        found = None
        if mem:
            m = mem[0].mem
            if len(mem) != 1 or m.base not in base or m.index in base:
                raise Refused('a stack address is an index %s' % where)
            home = base[m.base] + m.disp
            kind = 'lea' if ins.id == x86.X86_INS_LEA else 'read' if mem[0].access & capstone.CS_AC_READ else 'write'
            size = 1 if kind == 'lea' else mem[0].size
            if home + size > 0 and (m.index or home < 8 and not (kind == 'lea' and ops[0].reg in (x86.X86_REG_RBP, x86.X86_REG_R11))):
                raise Refused('an access that may reach the return address %s' % where)
            found = home, size, kind
        out.append(found)
        made, rsp = None, x86.X86_REG_RSP
        plain = [o for o in ops if o.type == x86.X86_OP_REG]
        if ins.id == x86.X86_INS_PUSH:
            if plain and plain[0].reg in base:
                raise Refused('a stack address is pushed %s' % where)
            base[rsp] -= 8
        elif ins.id == x86.X86_INS_POP:
            if not plain or plain[0].reg in RSP:
                raise Refused('a pop into rsp or memory %s' % where)
            base[rsp] += 8
        elif ins.id in (x86.X86_INS_SUB, x86.X86_INS_ADD) and plain and plain[0].reg == rsp:
            if ops[1].type != x86.X86_OP_IMM:
                raise Refused('rsp moves by a register %s' % where)
            base[rsp] += ops[1].imm if ins.id == x86.X86_INS_ADD else -ops[1].imm
            if ins.id == x86.X86_INS_SUB and frame is None:
                frame = base[rsp]
        elif ins.id == x86.X86_INS_MOV and len(plain) == 2 and plain[1].reg in base:
            made = plain[0].reg, base[plain[1].reg]
        elif ins.id == x86.X86_INS_LEA and found and plain[0].reg in (rsp, x86.X86_REG_RBP, x86.X86_REG_R11):
            made = plain[0].reg, found[0]
        elif ins.id == x86.X86_INS_XOR and len(plain) == 2 and plain[0].reg not in base and plain[1].reg == rsp:
            pass                                         # the stack cookie: rsp is the same number on both sides
        elif any(o.reg in RSP or o.access & capstone.CS_AC_READ and any(ins.reg_name(o.reg) in _names(ins, g) for g in base) for o in plain) \
                or any(g != rsp and g in base for g in ins.regs_read):
            raise Refused('a stack address is used %s' % where)
        written = {ins.reg_name(w) for w in ins.regs_access()[1]}
        if ins.group(capstone.CS_GRP_CALL):
            written |= {ins.reg_name(g) for g in VOLATILE}
        for g in [g for g in base if g != rsp and written & _names(ins, g)]:
            del base[g]
        lost = {g for g in lost if not written & _names(ins, g)}
        if made:
            base[made[0]] = made[1]
            if made[0] == x86.X86_REG_RBP:
                if kept is not None:
                    raise Refused('rbp is made a frame register twice %s' % where)
                kept = made[1]
        if ins.id == x86.X86_INS_RET or ins.id == x86.X86_INS_JMP and frame is not None:
            if ins.id == x86.X86_INS_RET and (base[rsp] or ops):
                raise Refused('rsp is not back at the return address %s' % where)
            base[rsp] = frame if frame is not None else 0
            if kept is not None:                         # the code after an epilogue is reached from the body
                base[x86.X86_REG_RBP] = kept
            for g in [g for g in base if g in VOLATILE]:
                del base[g]
    return out, -(frame or 0)


def _names(ins, reg):
    """The names of a 64-bit register and its lower parts."""
    n = ins.reg_name(reg)
    if n[1:].isdigit():
        return {n, n + 'd', n + 'w', n + 'b'}
    return {n, 'e' + n[1:], n[1:]} | ({n[1:] + 'l'} if n[-1] in 'pi' else {n[1] + 'l', n[1] + 'h'})


def _save_slots(records, frame):
    """{register: slot} for the registers a function's unwind records save in home slots; None where _saves() is None."""
    if _saves(records, frame) is None:
        return None
    out = {}
    for u in records:
        i = 0
        while i < u[2]:
            op, info = u[5 + 2 * i] & 15, u[5 + 2 * i] >> 4
            if op in (4, 5):
                at = struct.unpack_from('<H', u, 6 + 2 * i)[0] * 8 if op == 4 else struct.unpack_from('<I', u, 6 + 2 * i)[0]
                slot = (at - frame) // 8
                if slot >= 1 and (at % 8 or op == 5 or out.setdefault(info, slot) != slot):
                    return None
            elif op > 5 and struct.unpack_from('<H', u, 6 + 2 * i)[0] * 16 + 16 > frame:
                return None
            i += {0: 1, 1: 3 if info else 2, 2: 1, 3: 1, 4: 2, 5: 3, 8: 2, 9: 3}[op]
    return out if len(set(out.values())) == len(out) else None


def joint(ours, orig, containing, records, params):
    """({our slot: original's}, {register number: (our slot, original's)}) when saves and locals of the home slots moved
    together. `records` are both sides' raw unwind records, `params` the number of argument slots the source declares."""
    (a, fa), (b, fb) = _accesses(ours), _accesses(orig)
    if fa != fb:
        raise Refused('not the same frame')
    saves = [_save_slots(r, fa) for r in records]
    if None in saves:
        raise Refused('an unwind record is missing or not understood')
    pushed = [_saves(r, fa)[0] for r in records]
    ren = {}
    for k, (x, y) in enumerate(zip(a, b)):
        if (x is None) != (y is None) or x and (x[0] < 8) != (y[0] < 8) or x and (x[1:] != y[1:]):
            raise Refused('a stack access on one side only')
        if x is None or x[0] < 8:
            if k in containing or x and x[0] != y[0]:
                raise Refused('a differing instruction does not use a home slot')
            continue
        if x[0] % 8 != y[0] % 8:
            raise Refused('the home slots are not renamed one for one')
        for n in range((x[0] % 8 + x[1] - 1) // 8 + 1):
            p, q = x[0] // 8 + n, y[0] // 8 + n
            if ren.setdefault(p, q) != q:
                raise Refused('the home slots are not renamed one for one')
            for side, slot, ins in ((0, p, ours[k]), (1, q, orig[k])):
                reg = next((g for g, s in saves[side].items() if s == slot), None)
                if reg is not None and not (ins.id == x86.X86_INS_MOV and x[1] == 8 and x[0] % 8 == 0 and
                                            any(CALLEE_SAVED.get(o.reg) == reg for o in ins.operands if o.type == x86.X86_OP_REG)):
                    raise Refused('a slot that holds a callee-saved register is used for something else')
                if reg is None and x[2] == 'write' and any(
                        CALLEE_SAVED[o.reg] not in pushed[side] and CALLEE_SAVED[o.reg] not in saves[side]
                        for o in ins.operands if o.type == x86.X86_OP_REG and o.reg in CALLEE_SAVED):
                    raise Refused('a callee-saved register is stored that no unwind record saves')
        if k in containing:
            i, j = ours[k], orig[k]
            if not i.disp_size or (i.disp_offset, i.disp_size) != (j.disp_offset, j.disp_size) or any(
                    not i.address + i.disp_offset <= n < i.address + i.disp_offset + i.disp_size for n in containing[k]):
                raise Refused('bytes other than the displacement differ')
    if len(set(ren.values())) != len(ren):
        raise Refused('the slot renaming is not one to one')
    if set(saves[0]) != set(saves[1]) or any(ren.get(s) != saves[1][g] for g, s in saves[0].items()):
        raise Refused('the two save registers differently')
    if any(s > 4 for side in saves for s in side.values()):
        raise Refused('a register is saved outside the home slots')
    for p, q in ren.items():
        if p != q and (p > 4 or q > params and q > 4):
            raise Refused('a slot of an argument on the stack changes')
        if p != q and q > 4 and not _written_first(orig, b, q):
            raise Refused('the original may use the value of an argument on the stack')
    return ren, {g: (s, saves[1][g]) for g, s in saves[0].items() if s != saves[1][g]}


def _written_first(insns, accesses, slot):
    """Whether the function's first use of a slot is a write, with at most its address taken before and no call between."""
    taken = False
    for ins, x in zip(insns, accesses):
        if x and x[0] >= 8 and x[0] // 8 <= slot <= (x[0] + x[1] - 1) // 8:
            if x[2] != 'lea':
                return x[2] == 'write'
            taken = True
        if taken and ins.group(capstone.CS_GRP_CALL):
            return False
    return False


def argument_slots(src, va):
    """How many arguments the definition of `va` in a source takes: parameters, `this` and the address of a result returned
    in memory (counted only where the return type is plainly a class). 0 where it can't be told."""
    import consistency
    from signatures import signature
    for x in consistency.declarations(src):
        if x['kind'] == 'def' and x['va'] == va_key(va):
            sig = signature(x['proto'])
            if not sig or '...' in x['proto']:
                return 0
            result = sig[0].replace('const', '').strip()
            by_address = bool(result) and result[-1] not in '*&' and not re.fullmatch(
                r'(?:(?:un)?signed|void|bool|char|wchar_t|short|int|long|float|double|__int64|\s)+', result)
            return len(sig[1]) + bool(x['member']) + by_address
    return 0


def _move_codes(obj, o2, fsym, start, end, oframe, num_of):
    """Gives the UWOP_SAVE_NONVOL codes of the function in `o2` the slots of `num_of` {register number: (our bytes above the
    return address, the original's)}. Returns the number of codes, or why it can't."""
    # UWOP_SAVE_NONVOL(_FAR) offsets count from rsp after the prolog
    moved_codes = 0
    for si, s in enumerate(o2.sections):
        if s['name'] != '.pdata':
            continue
        for off, idx, kind in s['relocs']:
            t = obj.symbols[idx]
            if off % 12 or t['sec'] != fsym['sec']:
                continue
            begin = t['value'] + struct.unpack_from('<i', s['data'], off)[0]
            if not (start <= begin < end):
                continue
            xr = [r for r in s['relocs'] if r[0] == off + 8]
            if not xr:
                continue
            xsym = obj.symbols[xr[0][1]]
            xi = xsym['sec'] - 1
            xs = o2.sections[xi]
            p0 = xsym['value'] + struct.unpack_from('<i', s['data'], off + 8)[0]
            d = bytearray(xs['data'])
            count, i = d[p0 + 2], 0
            while i < count:
                op, info = d[p0 + 5 + 2 * i] & 15, d[p0 + 5 + 2 * i] >> 4
                if op == 4 and info in num_of:
                    new = (num_of[info][1] + oframe) // 8
                    old = struct.unpack_from('<H', d, p0 + 6 + 2 * i)[0]
                    if old * 8 != num_of[info][0] + oframe:
                        return 'our unwind info records a paired save at an unexpected offset'
                    struct.pack_into('<H', d, p0 + 6 + 2 * i, new)
                    moved_codes += 1
                elif op == 5 and info in num_of:
                    return 'a far save code for a paired register'
                i += {0: 1, 1: 2 if info == 0 else 3, 2: 1, 3: 1, 4: 2, 5: 3, 8: 2, 9: 3, 10: 1}.get(op, 1)
            xs['data'] = bytes(d)
    return moved_codes


def normalise(obj, fsym, img, va, params=0):
    """A copy of `obj` with the function's callee-saved register saves in the original's home slots. `params` is the number of
    argument slots the source declares (argument_slots()), for a local in the home of an unused argument on the stack.
    Returns (new obj, [notes]) or (None, [reason])."""
    sec_i = fsym['sec'] - 1
    sec = obj.sections[sec_i]
    data = sec['data']
    later = [s['value'] for s in obj.symbols.values() if s['sec'] == fsym['sec'] and s['type'] == 0x20 and s['value'] > fsym['value']]
    end = min(later) if later else len(data)
    start = fsym['value']
    ours_b = data[start:end]
    try:
        orig_b = img.read(va - BASE, len(ours_b))
    except ValueError:
        return None, ['the original is shorter']
    chain = img.unwind_chain(va - BASE)
    if not chain or chain[-1][1] - chain[0][0] != len(ours_b):
        return None, ['not the same length as the original']
    md = _md()
    ours = list(md.disasm(ours_b, 0))
    orig = list(md.disasm(orig_b, 0))
    if not ours or ours[-1].address + ours[-1].size != len(ours_b) or len(ours) != len(orig):
        return None, ['the two do not disassemble to the same instructions']
    for a, b in zip(ours, orig):
        if a.address != b.address or a.size != b.size or a.id != b.id:
            return None, ['the two do not disassemble to the same instructions']
    relocated = set()
    for off, idx, kind in sec['relocs']:
        if start <= off < end:
            relocated.update(range(off - start, off - start + REL_SIZE.get(kind, 4)))
    diff = [i for i in range(len(ours_b)) if i not in relocated and ours_b[i] != orig_b[i]]
    if not diff:
        return None, ['no differing bytes']
    od, oframe = _depths(ours)
    rd, rframe = _depths(orig)
    if oframe is None and rframe is None and _frameless(obj, fsym, start, end, img, va, ours, orig):
        oframe = rframe = 0
    if oframe is None or oframe != rframe:
        return None, ['no fixed frame, or not the same size']
    at = {ins.address: k for k, ins in enumerate(ours)}
    containing = {}
    for i in diff:
        a = i
        while a not in at:
            a -= 1
        containing.setdefault(at[a], []).append(i)
    records = [img.read(c[2], 4 + 2 * img.read(c[2], 4)[2]) for c in chain]
    mine = _our_records(obj, fsym, start, end)
    o2, notes = _apart(obj, fsym, start, end, ours, orig, orig_b, od, rd, oframe, containing, mine, records)
    if o2 is not None:
        return o2, notes
    try:
        ren, moved = joint(ours, orig, containing, (mine, records), params)
    except Refused as e:
        return None, notes + ['together: %s' % e]
    o2 = _with_displacements(obj, fsym, start, ours, orig_b, containing)
    o2.symbols = {i: dict(s) for i, s in obj.symbols.items()}
    codes = _move_codes(obj, o2, fsym, start, end, oframe, {g: (8 * x, 8 * y) for g, (x, y) in moved.items()})
    if isinstance(codes, str):
        return None, notes + ['together: %s' % codes]
    names = {n: g for g, n in NAMES.items()}
    held = {x: names[g] for g, (x, _) in moved.items()}
    return o2, ['saved registers and local(s) moved together to the original\'s home slots (%s; %d instruction(s), %d unwind code(s))' % (
        ', '.join('%s +%#x -> +%#x' % (held.get(x, 'local'), 8 * x, 8 * y) for x, y in sorted(ren.items()) if x != y), len(containing), codes)]


NAMES = {'rbx': 3, 'rbp': 5, 'rsi': 6, 'rdi': 7, 'r12': 12, 'r13': 13, 'r14': 14, 'r15': 15}


def _with_displacements(obj, fsym, start, ours, orig_b, which):
    """A copy of `obj` in which the instructions `which` of the function have the original's displacements."""
    sec_i = fsym['sec'] - 1
    out = bytearray(obj.sections[sec_i]['data'])
    for k in which:
        lo, n = ours[k].address + ours[k].disp_offset, ours[k].disp_size
        out[start + lo:start + lo + n] = orig_b[lo:lo + n]
    o2 = copy.copy(obj)
    o2.sections = [dict(s) for s in obj.sections]
    o2.sections[sec_i]['data'] = bytes(out)
    return o2


def _apart(obj, fsym, start, end, ours, orig, orig_b, od, rd, oframe, containing, mine, records):
    """normalise() where only saved registers or only locals moved."""
    ren, why = _locals(ours, orig, od, rd, containing, (_saves(mine, oframe), _saves(records, oframe)))
    if ren is None and any(not (_save_restore(ours[k]) and _save_restore(orig[k])) for k in containing):
        return None, [why]
    if ren is not None:
        return _with_displacements(obj, fsym, start, ours, orig_b, containing), ['local(s) moved to the original\'s home slots (%s; %d instruction(s))' % (
            ', '.join('+%#x -> +%#x' % (8 * x, 8 * y) for x, y in sorted(ren.items()) if x != y), len(containing))]
    pairing = {}   # reg -> (our home offset, original home offset)
    changed = []
    for k, bytes_ in sorted(containing.items()):
        a, b = ours[k], orig[k]
        sa, sb = _save_restore(a), _save_restore(b)
        if not sa or not sb or sa[0] != sb[0]:
            return None, ['a differing instruction is not a callee-saved register save or restore']
        disp_off, disp_size = a.disp_offset, a.disp_size
        if not disp_size or b.disp_offset != disp_off or b.disp_size != disp_size:
            return None, ['the displacement is not encoded the same way']
        if any(not (a.address + disp_off <= i < a.address + disp_off + disp_size) for i in bytes_):
            return None, ['bytes other than the displacement differ']
        ho, hr = sa[1] - od[k], sb[1] - rd[k]
        if ho not in HOME or hr not in HOME:
            return None, ['a displacement is not a home slot']
        if pairing.setdefault(sa[0], (ho, hr)) != (ho, hr):
            return None, ['a register goes to more than one slot']
        changed.append(k)
    if len({p[0] for p in pairing.values()}) != len(pairing) or len({p[1] for p in pairing.values()}) != len(pairing):
        return None, ['the slot pairing is not one to one']
    involved_o = {p[0] for p in pairing.values()} | {p[1] for p in pairing.values()}
    for side, insns, depth, which in (('our', ours, od, 0), ('original', orig, rd, 1)):
        for k, ins in enumerate(insns):
            disp = _rsp_mem(ins)
            if disp is None:
                continue
            home = disp - depth[k]
            sr = _save_restore(ins)
            if sr and sr[0] in pairing and home == pairing[sr[0]][which]:
                continue
            # a paired register stored to or loaded from any other place is an ordinary local (0x141341930 loads a string's
            # pointer into rbx); it is the same on both sides, and refused below when it touches a slot of the pairing
            if any(8 * s in involved_o for s in _slots(ins, home)):
                return None, ['%s side uses a paired home slot for something else' % side]
    # the rewrite: our displacements become the original's
    o2 = _with_displacements(obj, fsym, start, ours, orig_b, changed)
    o2.symbols = {i: dict(s) for i, s in obj.symbols.items()}
    moved_codes = _move_codes(obj, o2, fsym, start, end, oframe, {CALLEE_SAVED[r]: p for r, p in pairing.items()})
    if isinstance(moved_codes, str):
        return None, [moved_codes]
    names = {v: k for k, v in NAMES.items()}
    desc = ', '.join('%s home +%#x -> +%#x' % (names[CALLEE_SAVED[r]], p[0], p[1]) for r, p in sorted(pairing.items(), key=lambda x: CALLEE_SAVED[x[0]]))
    return o2, ['callee-saved register home slots moved to the original\'s (%s; %d instruction(s), %d unwind code(s))'
                % (desc, len(changed), moved_codes)]
