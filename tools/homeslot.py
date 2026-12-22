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
    every other save or restore of that register agrees with it;
  * no other instruction on either side touches any byte of a slot the pairing involves.

A local or temporary the compiler keeps in a home slot moves the same way (0x1407E8220: a string temporary in r8's home,
ours in rdx's). When the differing instructions are not saves or restores, normalise() accepts them instead if every
rsp access to a home slot, on every instruction of the function, follows one one-to-one renaming of whole slots (the
offset inside a slot unchanged; an access that reaches into a second slot renames that one too, to the next one), no slot that moves holds a callee-saved register, and nothing else differs. Home slots hold nothing at entry, so such a renaming cannot change what the function does.

A function with no frame at all has its home slots at [rsp+8] to [rsp+0x20] throughout, and the same checks apply to it with
a frame of 0. On both sides it must never move or copy rsp, make no call, reach the stack only through [rsp+d] above the
return address, and have one unwind record that holds nothing but register saves. A function that never moves rsp but fails
any of that is refused.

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


def _locals(ours, orig, od, rd, containing):
    """The slot renaming {our slot: original's} when only locals in home slots moved, or (None, reason)."""
    ren = {}
    saves = [{(_rsp_mem(i) - d) // 8 for i, d in zip(insns, depth) if _save_restore(i) and i.operands[0].type == x86.X86_OP_MEM}
             for insns, depth in ((ours, od), (orig, rd))]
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


def normalise(obj, fsym, img, va):
    """A copy of `obj` with the function's callee-saved register saves in the original's home slots.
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
    ren, why = _locals(ours, orig, od, rd, containing)
    if ren is None and any(not (_save_restore(ours[k]) and _save_restore(orig[k])) for k in containing):
        return None, [why]
    if ren is not None:
        out = bytearray(data)
        for k in containing:
            lo = start + ours[k].address + ours[k].disp_offset
            n = ours[k].disp_size
            out[lo:lo + n] = orig_b[lo - start:lo - start + n]
        o2 = copy.copy(obj)
        o2.sections = [dict(s) for s in obj.sections]
        o2.sections[sec_i]['data'] = bytes(out)
        return o2, ['local(s) moved to the original\'s home slots (%s; %d instruction(s))' % (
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
            if sr and sr[0] in pairing:
                if home != pairing[sr[0]][which]:
                    return None, ['%s side saves or restores a paired register elsewhere' % side]
                continue
            if any(8 * s in involved_o for s in _slots(ins, home)):
                return None, ['%s side uses a paired home slot for something else' % side]
    # the rewrite: our displacements become the original's
    out = bytearray(data)
    for k in changed:
        a = ours[k]
        lo = start + a.address + a.disp_offset
        out[lo:lo + a.disp_size] = orig_b[a.address + a.disp_offset:a.address + a.disp_offset + a.disp_size]
    o2 = copy.copy(obj)
    o2.sections = [dict(s) for s in obj.sections]
    o2.symbols = {i: dict(s) for i, s in obj.symbols.items()}
    o2.sections[sec_i]['data'] = bytes(out)
    # and our unwind codes for those saves: UWOP_SAVE_NONVOL(_FAR) offsets count from rsp after the prolog
    moved_codes = 0
    num_of = {CALLEE_SAVED[r]: p for r, p in pairing.items()}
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
                        return None, ['our unwind info records a paired save at an unexpected offset']
                    struct.pack_into('<H', d, p0 + 6 + 2 * i, new)
                    moved_codes += 1
                elif op == 5 and info in num_of:
                    return None, ['a far save code for a paired register']
                i += {0: 1, 1: 2 if info == 0 else 3, 2: 1, 3: 1, 4: 2, 5: 3, 8: 2, 9: 3, 10: 1}.get(op, 1)
            xs['data'] = bytes(d)
    names = {v: k for k, v in {'rbx': 3, 'rbp': 5, 'rsi': 6, 'rdi': 7, 'r12': 12, 'r13': 13, 'r14': 14, 'r15': 15}.items()}
    desc = ', '.join('%s home +%#x -> +%#x' % (names[CALLEE_SAVED[r]], p[0], p[1]) for r, p in sorted(pairing.items(), key=lambda x: CALLEE_SAVED[x[0]]))
    return o2, ['callee-saved register home slots moved to the original\'s (%s; %d instruction(s), %d unwind code(s))'
                % (desc, len(changed), moved_codes)]
