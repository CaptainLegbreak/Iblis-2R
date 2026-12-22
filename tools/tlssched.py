#!/usr/bin/env python3
"""The order of the instructions around a thread-safe static's TLS read: the matcher's third tolerance for LTCG.

A unit reads the guard's thread slot through _tls_index, and that load needs ecx: whatever the function holds in rcx has
to be stored before it. LTCG folds the index of an exe to 0 (tools/pgo.py removes the load), the register stays free,
and the retail build's scheduler moves the store past the gs:[0x58] read:

        ours, index load removed        the image
        mov [rsp+20h], rcx              mov [rsp+28h], rax
        mov [rsp+28h], rax              mov rax, gs:[58h]
        mov rax, gs:[58h]               mov [rsp+20h], rcx

No source can move it: the load that is in the way is only gone after the link. normalise() puts such a run in the
image's order, and refuses everything that is not exactly that:

  * only in a function whose _tls_index load tools/pgo.py folded, and only a run that holds the gs:[0x58] read or a
    guard's read of the thread's epoch (the load whose value is compared with the static's $TSS guard next), or that lies
    wholly between those two, where the index load stood (0x140B58480, 0x140650700: a saved parameter there trades places
    with the epoch's offset or with another saved parameter);
  * the run is straight-line code of at most RUN instructions: no call, no branch, no branch target inside it;
  * both sides have the same instructions, byte for byte (relocated fields aside, which are compared afterwards at the
    address they refer to, like any other), each only once;
  * no two instructions that change places depend on each other: neither writes a register or flag the other uses, and
    if one writes memory, the other's memory is provably elsewhere (another stack slot, the TLS pointer, or the epoch,
    which only the runtime's _Init_thread functions write).

It is used only after every other compare failed, and every use is recorded in the result.
"""
import copy, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import *
import capstone
from capstone import x86

RUN = 8
_FULL = {}


def _full(md, r):
    """The 64-bit register r is part of."""
    if not _FULL:
        for base in ('ax', 'bx', 'cx', 'dx'):
            for n in ('r' + base, 'e' + base, base, base[0] + 'l', base[0] + 'h'):
                _FULL[n] = 'r' + base
        for base in ('si', 'di', 'bp', 'sp'):
            for n in ('r' + base, 'e' + base, base, base + 'l'):
                _FULL[n] = 'r' + base
        for k in range(8, 16):
            for n in ('r%d' % k, 'r%dd' % k, 'r%dw' % k, 'r%db' % k):
                _FULL[n] = 'r%d' % k
    n = md.reg_name(r)
    return _FULL.get(n, n)


def _is_tls(ins):
    return ins.mnemonic == 'mov' and any(o.type == x86.X86_OP_MEM and o.mem.segment == x86.X86_REG_GS and not o.mem.base
                                         and not o.mem.index and o.mem.disp == 0x58 for o in ins.operands)


def _memory(ins, epochs=()):
    """[(place, start, end, written)]: place 'stack' (rsp + constant), 'tls' (gs:[0x58]) or None (anywhere)."""
    out = []
    for o in ins.operands:
        if o.type != x86.X86_OP_MEM or ins.mnemonic in ('lea', 'nop'):
            continue
        w = bool(o.access & capstone.CS_AC_WRITE)
        if ins.address in epochs:
            out.append(('epoch', 0, 4, False))
            continue
        if o.mem.segment == x86.X86_REG_GS:
            out.append(('tls', 0, 8, w))
        elif o.mem.base == x86.X86_REG_RSP and not o.mem.index and not o.mem.segment:
            out.append(('stack', o.mem.disp, o.mem.disp + o.size, w))
        else:
            out.append((None, 0, 0, w))
    return out


def _independent(md, a, b, epochs=()):
    ra, wa = ({_full(md, r) for r in s} for s in a.regs_access())
    rb, wb = ({_full(md, r) for r in s} for s in b.regs_access())
    if wa & (rb | wb) or wb & ra:
        return False
    for pa, sa, ea, xa in _memory(a, epochs):
        for pb, sb, eb, xb in _memory(b, epochs):
            if not (xa or xb):
                continue
            if 'epoch' in (pa, pb):
                continue
            if pa is None or pb is None:
                return False
            if pa == pb and sa < eb and sb < ea:
                return False
    return True


def normalise(obj, fsym, img, va):
    """A copy of `obj` with the run around each TLS read of `fsym` in the image's order. (new obj, [notes]) or
    (None, [reason])."""
    sec_i = fsym['sec'] - 1
    sec = obj.sections[sec_i]
    data = sec['data']
    start = fsym['value']
    later = [s['value'] for s in obj.symbols.values() if s['sec'] == fsym['sec'] and s['type'] == 0x20 and s['value'] > start]
    end = min(later) if later else len(data)
    chain = img.unwind_chain(va - BASE)
    if not chain or chain[-1][1] - chain[0][0] != end - start:
        return None, ['not the same length as the original']
    ours_b, orig_b = data[start:end], img.read(va - BASE, end - start)
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
    md.detail = True
    ours, orig = list(md.disasm(ours_b, 0)), list(md.disasm(orig_b, 0))
    for side in (ours, orig):
        if not side or side[-1].address + side[-1].size != len(ours_b):
            return None, ['a side does not disassemble to its end']
    fields = {off - start: REL_SIZE.get(kind, 4) for off, idx, kind in sec['relocs'] if start <= off < end}

    def key(ins, blank):
        b = bytearray(ins.bytes)
        for o, n in blank:
            b[o:o + n] = b'\0' * n
        return bytes(b)

    def blanks(ins):
        return [(o - ins.address, n) for o, n in fields.items() if ins.address <= o < ins.address + ins.size]

    def targets(insns):
        return {i.operands[0].imm for i in insns if i.group(capstone.CS_GRP_JUMP) and i.operands
                and i.operands[0].type == x86.X86_OP_IMM}
    joins = targets(ours) | targets(orig)
    guards = {off - start for off, idx, kind in sec['relocs'] if start <= off < end and '$TSS' in obj.symbols[idx]['name']}
    epochs = set()
    for q, c in enumerate(ours):
        if c.mnemonic == 'cmp' and any(c.address <= g < c.address + c.size for g in guards) and c.operands[1].type == x86.X86_OP_REG:
            for n in reversed(ours[max(0, q - 4):q]):
                if n.operands and n.operands[0].type == x86.X86_OP_REG and n.operands[0].reg == c.operands[1].reg:
                    if n.mnemonic == 'mov' and n.operands[1].type == x86.X86_OP_MEM:
                        epochs.add(n.address)
                    break
    between = set()         # the instructions from a gs:[0x58] read to the epoch load that follows it in the same block
    for q, n in enumerate(ours):
        if n.address in epochs:
            for p in range(q - 1, max(-1, q - 16), -1):
                if ours[p].address in targets(ours) or any(ours[p].group(g) for g in (capstone.CS_GRP_CALL, capstone.CS_GRP_JUMP, capstone.CS_GRP_RET)):
                    break
                if _is_tls(ours[p]):
                    between |= {m.address for m in ours[p:q + 1]}
                    break
    at_orig = {i.address: k for k, i in enumerate(orig)}
    out = bytearray(ours_b)
    moved_fields, runs, k = {}, [], 0
    while k < len(ours):
        a = ours[k]
        j = at_orig.get(a.address)
        if j is None:
            return None, ['the two sides fall out of step']
        if orig[j].size == a.size and key(a, blanks(a)) == key(orig[j], blanks(a)):
            k += 1
            continue
        # the shortest run from here that holds the same instructions on both sides
        run = None
        for n in range(2, RUN + 1):
            mine, theirs = ours[k:k + n], orig[j:j + n]
            if len(mine) < n or len(theirs) < n:
                break
            if mine[-1].address + mine[-1].size != theirs[-1].address + theirs[-1].size:
                continue
            place = []
            for t in theirs:
                fit = [q for q, m in enumerate(mine) if m.size == t.size and key(m, blanks(m)) == key(t, blanks(m))]
                if len(fit) != 1:
                    break
                place.append(fit[0])
            if len(place) == n and sorted(place) == list(range(n)):
                run = (mine, place)
                break
        if run is None:
            return None, ['a difference that is not the order of the same few instructions']
        mine, place = run
        if not any(_is_tls(m) or m.address in epochs for m in mine) and not all(m.address in between for m in mine):
            return None, ['the order differs away from a TLS read']
        if any(m.group(g) for m in mine for g in (capstone.CS_GRP_CALL, capstone.CS_GRP_JUMP, capstone.CS_GRP_RET)):
            return None, ['a call or branch in the run']
        if any(mine[0].address < t < mine[-1].address + mine[-1].size for t in joins):
            return None, ['a branch leads into the run']
        for x in range(len(place)):
            for y in range(x + 1, len(place)):
                if place[x] > place[y] and not _independent(md, mine[place[x]], mine[place[y]], epochs):
                    return None, ['the order differs between instructions that depend on each other']
        at = mine[0].address
        for q in place:
            m = mine[q]
            out[at:at + m.size] = m.bytes
            for o, n in blanks(m):
                moved_fields[start + m.address + o] = start + at + o
            at += m.size
        runs.append('%d instructions at +%#x' % (len(mine), mine[0].address))
        k += len(mine)
    if not runs:
        return None, ['nothing to reorder']
    o2 = copy.copy(obj)
    o2.sections = [dict(s) for s in obj.sections]
    o2.symbols = {i: dict(s) for i, s in obj.symbols.items()}
    s2 = o2.sections[sec_i]
    s2['data'] = data[:start] + bytes(out) + data[end:]
    s2['relocs'] = [(moved_fields.get(off, off), idx, kind) for off, idx, kind in sec['relocs']]
    return o2, ['the instructions around the TLS read put in the image\'s order (%s): the index load LTCG folded held them'
                % ', '.join(runs)]
