#!/usr/bin/env python3
"""LTCG's dropped arguments: evidence from the image, and the matcher's tolerance for them.

The retail build was linked with /LTCG. Where a callee never reads one of its parameters, link-time code generation
removes the setup of that argument at every call site: 7,717 of the 7,723 calls to FOG_DisplayHalt set ecx, r8 and r9
but never rdx (the message the reporter ignores). A unit compiled on its own still sets it, so its bytes cannot be
equal. build/ltcg_dropped_args.json lists the callees and parameters proven dropped, with the evidence;
match.py removes our setup of exactly those arguments and compares again, and records each removal in the result.

  ltcg.py --scan             count, for every direct call target, how often each argument register is set before
                             its calls; print the callees where a parameter is (nearly) never set
  ltcg.py --scan --write     also write them to build/ltcg_dropped_args.json (owner side; review the list first)

Entries with "manual": true were added by hand from a review of every call site (a constant LTCG propagated into a
callee with too few sites for the scan); --write keeps them. Each carries its evidence.

Only an instruction whose sole effect is to set that register is removed (lea/mov/xor into it), found by walking back
from the call inside its basic block, and only when nothing between it and the call reads the register. The removal
is tried only after a plain compare has failed, so a non-LTCG call site that does set the argument (FOG_DisplayHalt
has 6) still matches as it is.

Tail calls (a `jmp rel32` whose relocation leaves the function for the callee) are handled the same way, for the
register arguments of build/ltcg_dropped_args.json alone: never the proved-args file or the partial pass, never a stack
argument, never a jump inside the function. Their records carry "tail": true and the label says "tail call".
tools/ltcg_tailtest.py checks this (0x14006F640 EQUAL; a real argument before the tail call must fail).

One more shape is undone for those calls: our compiler zeroes the dropped argument's register and then builds other
arguments' constants from it (`xor r8d, r8d` then `lea edx, [r8 + 5]`), where the image, with no zero to build on,
loads the constant directly (`mov edx, 5`). When the only readers of that zeroed register before the call are such
32-bit `lea reg, [zeroed + disp]`, the zeroing is removed and each lea becomes `mov reg, disp`, which is the same value.
With several such leas the image loads the first constant and builds the others from it (`mov edx, 0x20` then
`lea r8d, [rdx - 0x1d]`), so the later ones become leas from the first. With no dependency left, the image's scheduler
may put the first load where the zeroing was rather than where its lea was; when the image has it at the zeroing's
place, it is laid out there.
"""
import argparse, bisect, collections, copy, json, os, re, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import *
import capstone
from capstone import x86

TABLE = os.path.join(ROOT, 'build', 'ltcg_dropped_args.json')
ARG_REGS = [
    {x86.X86_REG_RCX, x86.X86_REG_ECX, x86.X86_REG_CX, x86.X86_REG_CL},
    {x86.X86_REG_RDX, x86.X86_REG_EDX, x86.X86_REG_DX, x86.X86_REG_DL},
    {x86.X86_REG_R8, x86.X86_REG_R8D, x86.X86_REG_R8W, x86.X86_REG_R8B},
    {x86.X86_REG_R9, x86.X86_REG_R9D, x86.X86_REG_R9W, x86.X86_REG_R9B},
]
SETUP = ('lea', 'mov', 'movabs', 'xor', 'movzx', 'movsx', 'movsxd', 'or')


def _md():
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
    md.detail = True
    return md


PROVED = os.path.join(ROOT, 'build', 'ltcg_proved_args.json')
_TABLE = {}


def table(partial=False):
    """{callee: {'dropped': [...], ...}}: the reviewed entries, and what tools/ltcg_prove.py proved for every other callee.
    With `partial`, also the arguments a callee provably never reads though some call site still sets them."""
    key = tuple(os.path.getmtime(p) if os.path.exists(p) else 0 for p in (TABLE, PROVED)) + (partial,)
    if key not in _TABLE:
        t = {}
        if key[1]:
            d = json.load(open(PROVED))
            t = {int(k, 16): dict(dropped=v, proved=True) for k, v in d['callees'].items()}
            for k, v in d.get('partial', {}).items() if partial else ():
                k = int(k, 16)
                t[k] = dict(dropped=sorted(set(t.get(k, {}).get('dropped', [])) | set(v)), proved=True)
        if key[0]:
            for k, v in json.load(open(TABLE))['callees'].items():
                k = int(k, 16)
                extra = [p for p in t.get(k, {}).get('dropped', []) if p not in v['dropped']]
                t[k] = dict(v, dropped=sorted(v['dropped'] + extra))
        for k in [k for k in _TABLE if k[:2] != key[:2]]:
            del _TABLE[k]
        _TABLE[key] = t
    return _TABLE[key]


_REVIEWED = {}


def reviewed():
    """{callee: set of dropped parameters}: build/ltcg_dropped_args.json alone (the reviewed table), without what
    tools/ltcg_prove.py proved or the partial pass. Tail calls are stripped only for these entries."""
    key = os.path.getmtime(TABLE) if os.path.exists(TABLE) else 0
    if key not in _REVIEWED:
        _REVIEWED.clear()
        _REVIEWED[key] = {int(k, 16): set(v['dropped']) for k, v in json.load(open(TABLE))['callees'].items()} \
            if key else {}
    return _REVIEWED[key]


def unreviewed(recs):
    """[(callee, parameter counted from 0)] of the removal records (a result's "ltcg") that rest on an entry outside the
    reviewed table. strip() tries every proved entry, so a match can rest on one nobody has checked: match.py names it
    and submit.py refuses it until the verifier has checked every call site and the entry is in the table. (A record's
    "argument" counts from 1.)"""
    rev = reviewed()
    return sorted({(r['callee'], r['argument'] - 1) for r in recs if r['argument'] - 1 not in rev.get(int(r['callee'], 16), ())})


def _writes_only(ins, regs):
    """True if `ins` is a plain setup of one of `regs` (its only effect)."""
    if ins.mnemonic not in SETUP or not ins.operands or ins.operands[0].type != x86.X86_OP_REG:
        return False
    if ins.operands[0].reg not in regs:
        return False
    if ins.mnemonic in ('xor', 'or'):
        # xor edx, edx: a zeroing idiom only
        return len(ins.operands) == 2 and ins.operands[1].type == x86.X86_OP_REG and ins.operands[1].reg == ins.operands[0].reg
    return True


def _reads(ins, regs):
    try:
        r, _ = ins.regs_access()
    except capstone.CsError:
        return True
    return any(x in regs for x in r)


def _writes(ins, regs):
    try:
        _, w = ins.regs_access()
    except capstone.CsError:
        return True
    return any(x in regs for x in w)


def _stack_store(ins, p):
    """True if `ins` is `mov [rsp+0x20+8*(p-4)], reg/imm`: the plain store of stack argument p (p >= 4)."""
    if ins.mnemonic != 'mov' or len(ins.operands) != 2 or ins.operands[0].type != x86.X86_OP_MEM:
        return False
    m = ins.operands[0].mem
    return m.base == x86.X86_REG_RSP and m.index == 0 and m.disp == 0x20 + 8 * (p - 4) and \
        ins.operands[1].type in (x86.X86_OP_REG, x86.X86_OP_IMM)


def setups_before(insns, k, p, starts):
    """Index of the instruction that only sets argument p for the call at insns[k], or None: for p < 4 a write of
    its register, for p >= 4 a store of the stack argument at [rsp+0x20+8*(p-4)]. Walks back within the basic block:
    stops at a label (a branch target), a branch or another call."""
    if p >= 4:
        j = k - 1
        while j >= 0 and k - j <= 64:      # a store can stand far ahead of the call when a large local is filled in between
            ins = insns[j]
            if ins.group(capstone.CS_GRP_JUMP) or ins.group(capstone.CS_GRP_CALL) or ins.group(capstone.CS_GRP_RET):
                return None
            if _stack_store(ins, p):
                return j
            if ins.address in starts:
                return None
            j -= 1
        return None
    regs = ARG_REGS[p]
    j = k - 1
    while j >= 0 and k - j <= 16:
        ins = insns[j]
        if ins.group(capstone.CS_GRP_JUMP) or ins.group(capstone.CS_GRP_CALL) or ins.group(capstone.CS_GRP_RET):
            return None
        if _writes(ins, regs):
            return j if _writes_only(ins, regs) else None
        if _reads(ins, regs):
            return None
        if ins.address in starts:   # a branch lands here: the register may come from another path
            return None
        j -= 1
    return None


_R32 = {x86.X86_REG_EAX: 0, x86.X86_REG_ECX: 1, x86.X86_REG_EDX: 2, x86.X86_REG_EBX: 3, x86.X86_REG_ESP: 4,
        x86.X86_REG_EBP: 5, x86.X86_REG_ESI: 6, x86.X86_REG_EDI: 7, x86.X86_REG_R8D: 8, x86.X86_REG_R9D: 9,
        x86.X86_REG_R10D: 10, x86.X86_REG_R11D: 11, x86.X86_REG_R12D: 12, x86.X86_REG_R13D: 13, x86.X86_REG_R14D: 14,
        x86.X86_REG_R15D: 15}


_R64 = [x86.X86_REG_RAX, x86.X86_REG_RCX, x86.X86_REG_RDX, x86.X86_REG_RBX, x86.X86_REG_RSP, x86.X86_REG_RBP,
        x86.X86_REG_RSI, x86.X86_REG_RDI, x86.X86_REG_R8, x86.X86_REG_R9, x86.X86_REG_R10, x86.X86_REG_R11,
        x86.X86_REG_R12, x86.X86_REG_R13, x86.X86_REG_R14, x86.X86_REG_R15]


_FLAG_WRITERS = ('cmp', 'test', 'add', 'sub', 'xor', 'and', 'or', 'neg')


def _hoistable(ins, p):
    """True if `ins` is a register move, a lea or a constant (mov or xor) into argument register p, whole (32 or 64 bits),
    and nothing else: no load from memory, no read of the register itself."""
    if not _writes_only(ins, ARG_REGS[p]) or len(ins.operands) != 2 or ins.operands[0].size < 4:
        return False
    src = ins.operands[1]
    if ins.mnemonic == 'xor':
        return True
    if ins.mnemonic == 'mov':
        return src.type == x86.X86_OP_IMM or (src.type == x86.X86_OP_REG and src.reg not in ARG_REGS[p])
    return ins.mnemonic == 'lea' and src.mem.base not in ARG_REGS[p] and src.mem.index not in ARG_REGS[p]


def hoisted_setup(insns, j, p, callee_of):
    """The indexes of the calls the setup insns[j] of argument register p serves, when the compiler placed it before a
    branch and every one of them drops that argument (reviewed table); else None. Every path from it is followed. On each,
    the first instruction that touches the register must be a call, or a tail call out of the function, whose reviewed
    entry says argument p is never read. None when any path reads or writes the register first, calls anything else,
    returns, jumps indirectly, leaves the instructions given or comes back to the setup; and, when the setup changes the
    flags, when a path uses them before they are set again."""
    if not _hoistable(insns[j], p):
        return None
    rev, at = reviewed(), {i.address: k for k, i in enumerate(insns)}
    sites, seen, branched = set(), set(), False
    todo = [(j + 1, insns[j].mnemonic == 'xor')]
    while todo:
        k, flags = todo.pop()
        if (k, flags) in seen:
            continue
        seen.add((k, flags))
        if k == j or k >= len(insns):
            return None
        ins = insns[k]
        jump, call = ins.group(capstone.CS_GRP_JUMP), ins.group(capstone.CS_GRP_CALL)
        out = callee_of(ins)
        if call or (jump and out is not None):
            if out is None or p not in rev.get(out, ()) or (jump and ins.mnemonic != 'jmp'):
                return None
            sites.add(k)
            continue
        if ins.group(capstone.CS_GRP_RET) or ins.group(capstone.CS_GRP_INT) or _reads(ins, ARG_REGS[p]) or _writes(ins, ARG_REGS[p]):
            return None
        if flags:
            if _reads(ins, {x86.X86_REG_EFLAGS}):
                return None
            flags = ins.mnemonic not in _FLAG_WRITERS
        if jump:
            if not ins.operands or ins.operands[0].type != x86.X86_OP_IMM or ins.operands[0].imm not in at:
                return None
            branched = True
            todo.append((at[ins.operands[0].imm], flags))
            if ins.mnemonic == 'jmp':
                continue
        todo.append((k + 1, flags))
    return sorted(sites) if sites and branched else None


def _lea_from(ins, regs):
    """(destination register number, disp) if `ins` is `lea reg32, [R + disp]` with R in `regs` (no index), else None."""
    if ins.mnemonic != 'lea' or len(ins.operands) != 2 or ins.operands[0].type != x86.X86_OP_REG:
        return None
    d, m = ins.operands[0].reg, ins.operands[1].mem
    if d not in _R32 or d in regs or m.base not in regs or m.index != 0 or m.segment != 0:
        return None
    return _R32[d], m.disp


def _mov_imm(n, v):
    """`mov reg32, v` for register number n."""
    return (b'\x41' if n >= 8 else b'') + bytes([0xB8 + (n & 7)]) + struct.pack('<I', v & 0xFFFFFFFF)


def _lea_rel(n, b, disp):
    """`lea reg32, [reg64 b + disp]` for register numbers n and b."""
    rex = (4 if n >= 8 else 0) | (1 if b >= 8 else 0)
    short = -128 <= disp < 128
    out = (bytes([0x40 | rex]) if rex else b'') + b'\x8d' + bytes([(0x40 if short else 0x80) | ((n & 7) << 3) | (b & 7)])
    if b & 7 == 4:
        out += b'\x24'
    return out + (struct.pack('<b', disp) if short else struct.pack('<i', disp))


def _loads(insns, leas):
    """The direct loads for the leas of one zeroed register ({index: (n, disp)}): the first becomes `mov reg, disp`,
    and, as the compiler does when it has a constant in a register already, each later one is built from it by a lea
    when nothing between them changes that register. {index: bytes}."""
    order = sorted(leas)
    n0, d0 = leas[order[0]]
    out = {order[0]: _mov_imm(n0, d0)}
    fam = {_R64[n0]} | {r for r, i in _R32.items() if i == n0}
    for i in order[1:]:
        n, d = leas[i]
        kept = not any(_writes(insns[t], fam) for t in range(order[0] + 1, i))
        out[i] = _lea_rel(n, n0, d - d0) if kept else _mov_imm(n, d)
    return out


_IMG = []


def _mov_feeding(insns, j, k, starts):
    """For a removed `lea reg, [src + disp]` at insns[j] (the setup of a dropped argument of the call at insns[k]):
    the index of the `mov src32, imm` it was built from, when src is another argument register, that mov is the only
    write of src between it and the call, and nothing else reads src in between. Else None."""
    ins = insns[j]
    if ins.mnemonic != 'lea' or len(ins.operands) != 2 or ins.operands[1].type != x86.X86_OP_MEM:
        return None
    mem = ins.operands[1].mem
    if mem.index != 0 or mem.base == 0:
        return None
    src = next((r for r in range(16) if _R64[r] == mem.base), None)
    if src is None or src not in (1, 2, 8, 9):
        return None
    regs = None
    for p in range(4):
        if _R64[[1, 2, 8, 9][p]] == mem.base:
            regs = ARG_REGS[p]
    if regs is None:
        return None
    for i in range(j - 1, max(-1, j - 12), -1):
        x = insns[i]
        if x.address in starts and i != j - 1 and False:
            return None
        if x.group(capstone.CS_GRP_JUMP) or x.group(capstone.CS_GRP_CALL) or x.group(capstone.CS_GRP_RET):
            return None
        if _writes(x, regs):
            if x.mnemonic == 'mov' and _writes_only(x, regs) and x.operands[1].type == x86.X86_OP_IMM:
                # nothing between it and the call may read src, other than the removed lea
                if any(_reads(insns[q], regs) for q in range(i + 1, k) if q != j):
                    return None
                return i
            return None
        if _reads(x, regs):
            return None
    return None


def _image_bytes(va, n):
    """`n` bytes of the image at `va`, or None."""
    try:
        if not _IMG:
            _IMG.append(Image(settings()['image']))
        return _IMG[0].read(va - BASE, n)
    except Exception:
        return None


def zeroed_setup_before(insns, k, p, starts):
    """For the call at insns[k], argument register p (< 4) zeroed by `xor R, R` whose only readers before the call are
    32-bit `lea reg, [R + disp]`: (index of the xor, {index of each lea: (its register number, disp)}), else None.
    Walks back within the basic block like setups_before."""
    if p >= 4:
        return None
    regs = ARG_REGS[p]
    leas = {}
    j = k - 1
    while j >= 0 and k - j <= 16:
        ins = insns[j]
        if ins.group(capstone.CS_GRP_JUMP) or ins.group(capstone.CS_GRP_CALL) or ins.group(capstone.CS_GRP_RET):
            return None
        if _writes(ins, regs):
            if leas and ins.mnemonic == 'xor' and _writes_only(ins, regs):
                return j, leas
            return None
        if _reads(ins, regs):
            x = _lea_from(ins, regs)
            if x is None:
                return None
            leas[j] = x
        if ins.address in starts:
            return None
        j -= 1
    return None


def written_in_block(insns, k, p):
    """True if anything writes argument register p between the previous call/branch and the call at insns[k]."""
    j = k - 1
    while j >= 0 and k - j <= 24:
        ins = insns[j]
        if ins.group(capstone.CS_GRP_JUMP) or ins.group(capstone.CS_GRP_CALL) or ins.group(capstone.CS_GRP_RET):
            return False
        if _writes(ins, ARG_REGS[p]):
            return True
        j -= 1
    return False


# ---------------------------------------------------------------- the matcher's side

def _lead(insns):
    """How many bytes of a loop's first instructions the compiler wants in one 16-byte line: the leading whole
    instructions, five at most, that fit in 16 bytes, up to and including the first jump, call or return."""
    n = 0
    for ins in insns[:5]:
        if n + ins.size > 16:
            break
        n += ins.size
        if ins.group(capstone.CS_GRP_JUMP) or ins.group(capstone.CS_GRP_CALL) or ins.group(capstone.CS_GRP_RET):
            break
    return n


def _pad_bytes(at, align, lead):
    """The padding before a block at offset `at`. A loop head (lead > 0) stays where it is when at least 8 bytes, and all
    of its _lead() bytes, fit before the next 16-byte line; every other padded block is always aligned. The rule comes
    from the layout alone. It predicts every decision of our compiler for 182 test loops at 16 offsets each, and none of
    the 7,408 padded loop heads in verified functions contradicts it."""
    n = -at % align
    return 0 if lead and n >= max(8, lead) else n


def _bare_pad(at, image):
    """The padding before a loop head at offset `at` that has none in our object: what aligns it to 16 bytes, and only
    where `image`, the original's bytes from `at` on, has exactly that padding there."""
    n = -at % 16
    return n if n and image[:n] == NOPS_FOR(n) else 0


def _reaches(distance):
    """Whether a branch reaches that far in its short form."""
    return -0x80 <= distance <= 0x7F


# the multi-byte nops MSVC pads with, by length
_NOPS = {1: '90', 2: '6690', 3: '0f1f00', 4: '0f1f4000', 5: '0f1f440000', 6: '660f1f440000', 7: '0f1f8000000000',
         8: '0f1f840000000000', 9: '660f1f840000000000', 10: '66660f1f840000000000', 11: '6666660f1f840000000000'}


def NOPS_FOR(n):
    """`n` bytes of padding as MSVC lays it out: one nop up to 11 bytes, then 4 + the rest (the image's own loop heads:
    every sampled pad of 12 to 15 bytes is 4+8, 4+9, 4+10 or 4+11)."""
    b = b''
    while n:
        k = n if n <= 11 else 4
        b += bytes.fromhex(_NOPS[k])
        n -= k
    return b


def _is_nop(ins):
    return ins.mnemonic == 'nop' or (ins.mnemonic == 'xchg' and ins.op_str in ('ax, ax', 'eax, eax'))


class _Data:
    """One entry or byte of a jump table, with what strip() asks of an instruction."""
    mnemonic, op_str, operands, imm_offset, disp_offset = 'db', '', (), 0, 0

    def __init__(self, address, data):
        self.address, self.bytes, self.size = address, bytes(data), len(data)

    def group(self, _):
        return False

    def regs_access(self):
        return (), ()


def strip(obj, fsym, marker_for, drops, hoisted=False):
    """A copy of `obj` with our setup of each dropped argument removed from the function `fsym`. `marker_for(sym)` gives
    a callee symbol's address; `drops` is table(). With `hoisted`, also the setups hoisted_setup() accepts, each record
    marked "hoisted". Returns (new obj, [removal records]) or (None, [])."""
    sec_i = fsym['sec'] - 1
    sec = obj.sections[sec_i]
    data = sec['data']
    rel_at = {off: idx for off, idx, kind in sec['relocs'] if kind.startswith('REL32')}
    md = _md()
    # the whole section (with /Gy it is this function, its jump tables and nothing else that is code)
    later = [s['value'] for s in obj.symbols.values() if s['sec'] == fsym['sec'] and s['type'] == 0x20 and s['value'] > fsym['value']]
    end = min(later) if later else len(data)
    # the function's jump tables follow its code, and their bytes aren't instructions, even where they happen to decode as some: they
    # are kept as data. A table begins at the first label the code refers to by its offset from the image base further down
    tables = [obj.symbols[idx]['value'] for off, idx, kind in sec['relocs'] if kind == 'ADDR32NB'
              and obj.symbols[idx]['sec'] == fsym['sec'] and fsym['value'] <= off < obj.symbols[idx]['value'] < end]
    code = min(tables) if tables else end
    insns = list(md.disasm(data[fsym['value']:code], fsym['value']))
    if not insns or insns[-1].address + insns[-1].size != code:
        return None, []
    entries = {off for off, idx, kind in sec['relocs'] if kind == 'ADDR32NB' and code <= off < end}
    at = code
    while at < end:
        insns.append(_Data(at, data[at:at + (4 if at in entries else 1)]))
        at += insns[-1].size
    targets = set()
    for ins in insns:
        if ins.group(capstone.CS_GRP_JUMP) and ins.operands and ins.operands[0].type == x86.X86_OP_IMM \
                and (ins.address + ins.size - (ins.imm_offset and 0)) not in rel_at:
            if not any(o in rel_at for o in range(ins.address, ins.address + ins.size)):
                targets.add(ins.operands[0].imm)
    cut, recs, repl, zsites, fsites = [], [], {}, {}, {}
    rev = reviewed()
    for k, ins in enumerate(insns):
        # a call, or a tail call: a `jmp rel32` whose relocation leaves this function for the callee (never a jump
        # inside the function). Tail calls take only the reviewed table's register arguments: LTCG drops the setup
        # before a tail call as it does before a call, and the stack arguments of a tail call sit above the frame
        tail = ins.mnemonic == 'jmp' and ins.size == 5 and ins.bytes[0] == 0xE9
        if not (ins.mnemonic == 'call' or tail) or ins.size != 5:
            continue
        idx = rel_at.get(ins.address + 1)
        if idx is None:
            continue
        if tail and obj.symbols[idx]['sec'] == fsym['sec']:
            continue
        callee = marker_for(obj.symbols[idx])
        if callee not in drops:
            continue
        for p in drops[callee]['dropped']:
            if tail and (p >= 4 or p not in rev.get(callee, ())):
                continue
            j = setups_before(insns, k, p, targets)
            if j is not None and j not in cut:
                cut.append(j)
                recs.append(dict(at='+%#x' % (insns[j].address - fsym['value']), callee=va_key(callee),
                                 name=drops[callee].get('name', ''), argument=p + 1,
                                 removed='%s %s' % (insns[j].mnemonic, insns[j].op_str), bytes=bytes(insns[j].bytes).hex()))
                if tail:
                    recs[-1]['tail'] = True
                m = _mov_feeding(insns, j, k, targets)
                if m is not None:
                    fsites[insns[j].address] = insns[m].address
                continue
            if j is not None:
                continue
            z = zeroed_setup_before(insns, k, p, targets)
            if z is None or z[0] in cut or any(i in cut or insns[i].address in repl for i in z[1]):
                continue
            j, leas = z
            cut.append(j)
            for i, b in _loads(insns, leas).items():
                repl[insns[i].address] = b
            zsites[insns[j].address] = insns[min(leas)].address
            recs.append(dict(at='+%#x' % (insns[j].address - fsym['value']), callee=va_key(callee),
                             name=drops[callee].get('name', ''), argument=p + 1,
                             removed='%s %s' % (insns[j].mnemonic, insns[j].op_str), bytes=bytes(insns[j].bytes).hex(),
                             loads=['%s %s -> %s' % (insns[i].mnemonic, insns[i].op_str, repl[insns[i].address].hex())
                                    for i in sorted(leas)]))
            if tail:
                recs[-1]['tail'] = True
    if hoisted:
        def callee_of(ins):
            idx = rel_at.get(ins.address + 1) if ins.size == 5 and ins.mnemonic in ('call', 'jmp') else None
            if idx is None or (ins.mnemonic == 'jmp' and obj.symbols[idx]['sec'] == fsym['sec']):
                return None
            return marker_for(obj.symbols[idx])
        found = []
        for j, ins in enumerate(insns):
            for p in range(4):
                if j in cut or ins.address in repl or not _hoistable(ins, p):
                    continue
                sites = hoisted_setup(insns, j, p, callee_of)
                if sites:
                    found.append(j)
                    for callee in sorted({callee_of(insns[k]) for k in sites}):
                        recs.append(dict(at='+%#x' % (ins.address - fsym['value']), callee=va_key(callee),
                                         name=drops.get(callee, {}).get('name', ''), argument=p + 1, hoisted=True,
                                         calls=['+%#x' % (insns[k].address - fsym['value']) for k in sites if callee_of(insns[k]) == callee],
                                         removed='%s %s' % (ins.mnemonic, ins.op_str), bytes=bytes(ins.bytes).hex()))
        if not found:
            return None, []
        cut += found
    if not cut:
        return None, []
    gone = set(insns[j].address for j in cut)
    # alignment padding: a run of nops that ends at a 16-byte-aligned branch target (a loop head) is the compiler's
    # padding; removing bytes before it moves the target, so the run is re-made to keep it aligned, as the compiler
    # would have
    pad = {}
    # loop heads: targets of a backward branch (the compiler aligns those to 16 even when no padding was needed)
    heads = set()
    for ins in insns:
        if ins.group(capstone.CS_GRP_JUMP) and ins.operands and ins.operands[0].type == x86.X86_OP_IMM \
                and ins.operands[0].imm <= ins.address:
            heads.add(ins.operands[0].imm)
    for k, ins in enumerate(insns):
        if ins.address in targets and ins.address % 16 == 0:
            j = k
            while j > 0 and _is_nop(insns[j - 1]):
                j -= 1
            if j < k and not (k - j == 1 and insns[j].size == 1 and j and insns[j - 1].mnemonic == 'call'):
                pad[insns[j].address] = [insns[i].address for i in range(j, k)]
    # a loop head with no padding of its own: the compiler aligns a loop head when that costs few bytes, which the
    # removal can change; it is padded below only where the image has exactly that padding before it
    bare = set(a for a in heads if a > fsym['value'] and a in {i.address for i in insns}
               and not any(a in run or a == st for st, run in pad.items()))
    for k, ins in enumerate(insns):
        if ins.address in bare and k and _is_nop(insns[k - 1]):
            bare.discard(ins.address)
    padded = set(a for run in pad.values() for a in run)
    # a jump table in the section after the code is 4-aligned with nops before it: made again where it moves
    tstart = None
    for off, idx, kind in sec['relocs']:
        t = obj.symbols[idx]
        if kind == 'ADDR32NB' and t['sec'] == fsym['sec'] and fsym['value'] < t['value'] < end \
                and fsym['value'] <= off < t['value']:   # code refers forward to its table; the table back to code
            tstart = t['value'] if tstart is None else min(tstart, t['value'])
    tpad = []
    if tstart is not None:
        k = next((i for i, ins in enumerate(insns) if ins.address >= tstart), None)
        if k is not None and insns[k].address == tstart:
            j = k
            while j > 0 and _is_nop(insns[j - 1]):
                j -= 1
            tpad = [insns[i].address for i in range(j, k)]
            if tpad:
                pad[tpad[0]] = tpad
                padded.update(tpad)
                tpad_align = 4

    # lay out again: the new offset of every instruction start
    want = None
    if True:
        try:
            v = marker_for(fsym)
        except Exception:
            v = None
        if isinstance(v, int):
            want = _image_bytes(v, end - fsym['value'] + 16)
    byaddr = {ins.address: ins for ins in insns}
    # a dropped argument built from another argument's constant (`mov edx, 0xa` ... `lea ecx, [rdx - 9]`): with no
    # lea left, the image's scheduler loads that constant where the lea was, just before the call. Tried first, and
    # kept only where the image has the load there.
    fwd = {}
    if want is not None and fsites:
        at = fsym['value']
        for ins in insns:
            if ins.address in gone:
                m = fsites.get(ins.address)
                if m is not None:
                    b = bytes(byaddr[m].bytes)
                    o = at - fsym['value']
                    if want[o:o + len(b)] == b:
                        fwd[ins.address] = m
                    at += 0 if m not in fwd.values() else len(b)
                continue
            if ins.address in fsites.values() and ins.address not in fwd.values():
                # assume it moves; undone below if the image disagrees
                continue
            at += ins.size
        # the trial walk above skipped every candidate mov; redo the decision exactly in the real layout below
    starts = [ins.address for ins in insns]
    short = set()
    layout = []
    moved = set(fwd.values())
    old_slot = {}
    at = fsym['value']
    for ins in insns:
        old_slot[ins.address] = len(layout)
        if ins.address in gone:
            m = fwd.get(ins.address)
            if m is not None:
                b = bytes(byaddr[m].bytes)
                layout.append((ins.address, None, b))   # a label on the moved load stays where its block starts
                at += len(b)
                continue
            la = zsites.get(ins.address)
            if la is not None and want is not None:
                b = repl[la]
                o = at - fsym['value']
                if want[o:o + len(b)] == b:
                    layout.append((ins.address, None, b))
                    at += len(b)
                    moved.add(la)
            continue
        if ins.address in moved:
            continue
        if ins.address in pad:
            align = 4 if tpad and ins.address == tpad[0] else 16
            lead = 0
            if align == 16:
                k = bisect.bisect_right(starts, pad[ins.address][-1])
                if starts[k] in heads:
                    lead = _lead([x for x in insns[k:k + 16] if x.address not in gone])
            layout.append((None, None, ('pad', align, lead)))
            at += _pad_bytes(at, align, lead)
            for a in pad[ins.address]:
                old_slot[a] = len(layout) - 1
            continue
        if tstart is not None and not tpad and ins.address == tstart:
            # the table lay on a multiple of 4 by itself, so the compiler wrote no nops before it; the removals moved it
            layout.append((None, None, ('pad', 4, 0)))
            at += _pad_bytes(at, 4, 0)
            old_slot[ins.address] = len(layout)
        if ins.address in bare and want is not None:
            # whether it is padded is decided in the layout below, once the branches before it have their final length
            at += _bare_pad(at, want[at - fsym['value']:])
            layout.append((None, None, ('bare',)))
            old_slot[ins.address] = len(layout)
        if ins.address in padded:
            continue
        if ins.address in repl:
            layout.append((ins.address, None, repl[ins.address]))
            at += len(repl[ins.address])
            continue
        layout.append((ins.address, ins, None))
        at += ins.size

    # removing dropped-argument bytes can bring a rel32 branch inside the rel8 range; like LTCG, re-layout and
    # shorten such branches to their shortest form before comparing. The padding before a loop can also push the target
    # of a short branch out of reach: that branch then has no other form than the long one
    slot_at = []
    long = set()        # short branches whose target is now out of their reach: written in the 6 (or 5) byte form

    def pad_size(at, payload):
        return _bare_pad(at, want[at - fsym['value']:]) if payload[0] == 'bare' else _pad_bytes(at, *payload[1:])

    def branch_size(old, ins):
        if old in short:
            return 2
        if old in long:
            return 5 if ins.bytes[0] == 0xEB else 6
        return ins.size

    def is_short(ins):
        b0 = ins.bytes
        return ins.size == 2 and (b0[0] == 0xEB or 0x70 <= b0[0] <= 0x7F)

    settled = False
    for _ in range(2 * len(insns) + 4):
        slot_at = [fsym['value']] * (len(layout) + 1)
        at = fsym['value']
        for i, (old, ins, payload) in enumerate(layout):
            slot_at[i] = at
            if ins is not None:
                at += branch_size(old, ins)
            elif isinstance(payload, tuple):
                at += pad_size(at, payload)
            else:
                at += len(payload)
        slot_at[len(layout)] = at

        def map_new(off):
            if off >= end:
                return off - end + slot_at[len(layout)]
            if off < fsym['value']:
                return off
            k = bisect.bisect_right(starts, off) - 1
            a = starts[k]
            v = slot_at[old_slot[a]]
            if a in gone or a in padded:
                return v
            return v + (off - a)

        changed = False
        for old, ins, payload in layout:
            if ins is None or old is None or old in short:
                continue
            b0 = bytes(ins.bytes)
            is_jmp = ins.size == 5 and b0[0] == 0xE9
            is_jcc = ins.size == 6 and b0[0] == 0x0F and 0x80 <= b0[1] <= 0x8F
            if not (is_jmp or is_jcc) or not ins.operands or ins.operands[0].type != x86.X86_OP_IMM:
                continue
            if any(o in rel_at for o in range(ins.address, ins.address + ins.size)):
                continue
            nd = map_new(ins.operands[0].imm) - (slot_at[old_slot[old]] + 2)
            if ins.operands[0].imm > old:
                nd -= ins.size - 2      # a forward target comes closer by the bytes this branch loses
            o = slot_at[old_slot[old]] - fsym['value']
            if want is not None and want[o:o + len(b0) - 4] == b0[:-4]:
                continue        # the image kept this one long (0x14020EE30), as the compiler does near the limit
            if _reaches(nd):
                short.add(old)
                changed = True
        if changed:
            continue
        # a short branch that no longer reaches its target gets its long form, one at a time from the top
        for old, ins, payload in layout:
            if ins is None or old is None or old in long or not (old in short or is_short(ins)) or not ins.operands \
                    or ins.operands[0].type != x86.X86_OP_IMM:
                continue
            nd = map_new(ins.operands[0].imm) - (slot_at[old_slot[old]] + 2)
            o = slot_at[old_slot[old]] - fsym['value']
            # the padding of a loop this branch passes can only be seen in the image once the branch has its long form
            # (0x140403510): where the image has that form here, with every byte before it equal, it is used
            b0 = ins.bytes[0]
            grown = want is not None and old not in short and is_short(ins) and _reaches(nd) and not _reaches(nd + 15) \
                and want[o:o + (1 if b0 == 0xEB else 2)] == (b'\xe9' if b0 == 0xEB else bytes([0x0F, b0 + 0x10]))
            if grown:
                long.add(old)
                changed = True
                break
            if not _reaches(nd):
                if old in short:
                    return None, []
                long.add(old)
                changed = True
                break
        if not changed:
            settled = True
            break
    if not settled:
        return None, []

    pos = {a: slot_at[old_slot[a]] for a in old_slot}
    pos[end] = slot_at[len(layout)]
    at = slot_at[len(layout)]

    def new(off):
        """New offset of old offset `off` (an offset inside a removed instruction maps to where it was)."""
        if off >= end:
            return off - end + pos[end]
        if off < fsym['value']:
            return off
        i = bisect.bisect_right(starts, off) - 1
        a = starts[i]
        if a in gone or a in padded:
            return pos[a]
        return pos[a] + (off - a)

    # rebuild the bytes, fixing every relative branch inside the section that is not relocated
    out = bytearray(data[:fsym['value']])
    at = fsym['value']
    for old, ins, payload in layout:
        if ins is None:
            if isinstance(payload, tuple):
                payload = NOPS_FOR(pad_size(at, payload))
            out += payload
            at += len(payload)
            continue
        relocated = any(o in rel_at for o in range(ins.address, ins.address + ins.size))
        if old in short:
            b0 = bytes(ins.bytes)
            op = 0xEB if b0[0] == 0xE9 else 0x70 + (b0[1] - 0x80)
            t = ins.operands[0].imm
            nd = new(t) - (new(old) + 2)
            if not -128 <= nd < 128:
                return None, []
            out += bytes([op, nd & 0xFF])
            at += 2
            continue
        if old in long:
            b0 = bytes(ins.bytes)
            op = b'\xe9' if b0[0] == 0xEB else bytes([0x0F, 0x80 + (b0[0] - 0x70)])
            out += op + struct.pack('<i', new(ins.operands[0].imm) - (new(old) + len(op) + 4))
            at += len(op) + 4
            continue
        b = bytearray(ins.bytes)
        if not relocated and (ins.group(capstone.CS_GRP_JUMP) or ins.group(capstone.CS_GRP_CALL)) and ins.operands                 and ins.operands[0].type == x86.X86_OP_IMM:
            t = ins.operands[0].imm
            nd = new(t) - (new(ins.address) + ins.size)
            n = ins.imm_size if ins.imm_size else (1 if ins.size == 2 else 4)
            if n == 1:
                if not -128 <= nd < 128:
                    return None, []
                b[-1] = nd & 0xFF
            else:
                b[-4:] = struct.pack('<i', nd)
        out += b
        at += len(b)
    out += data[end:]
    o2 = copy.copy(obj)
    o2.sections = [dict(s) for s in obj.sections]
    o2.symbols = {i: dict(s) for i, s in obj.symbols.items()}
    s2 = o2.sections[sec_i]
    s2['data'] = bytes(out)
    s2['relocs'] = [(new(off) if fsym['value'] <= off < end else off - (end - new(end)) if off >= end else off, idx, kind)
                    for off, idx, kind in sec['relocs'] if not (fsym['value'] <= off < end and starts[bisect.bisect_right(starts, off) - 1] in gone)]
    for s in o2.symbols.values():
        if s['sec'] == fsym['sec'] and s['value'] >= fsym['value']:
            s['value'] = new(s['value'])
    # references from other sections into this one (the .pdata end, scope tables): the addend sits in the field
    for si, sx in enumerate(o2.sections):
        if si == sec_i:
            continue
        d = bytearray(sx['data'])
        changed = False
        for off, idx, kind in sx['relocs']:
            t = obj.symbols[idx]
            if t['sec'] != fsym['sec'] or kind not in ('ADDR32NB', 'ADDR64', 'REL32'):
                continue
            n = 8 if kind == 'ADDR64' else 4
            a = struct.unpack_from('<q' if n == 8 else '<i', d, off)[0]
            na = new(t['value'] + a) - new(t['value'])
            if na != a:
                struct.pack_into('<q' if n == 8 else '<i', d, off, na)
                changed = True
        if changed:
            sx['data'] = bytes(d)
    _move_unwind_codes(obj, o2, fsym, end, new)
    _move_ip2state(obj, o2, fsym, end, new)
    return o2, recs


def _fh4_read(b, p):
    n = {0: 1, 2: 1, 4: 1, 6: 1, 8: 1, 10: 1, 12: 1, 14: 1, 1: 2, 5: 2, 9: 2, 13: 2, 3: 3, 11: 3, 7: 4, 15: 5}[b[p] & 15]
    if n == 5:
        return struct.unpack_from('<I', b, p + 1)[0], p + 5
    return int.from_bytes(b[p:p + n], 'little') >> min(n, 4), p + n


def _fh4_write(v):
    for n in (1, 2, 3, 4):
        if v < 1 << (7 * n):
            return ((v << n) | ((1 << (n - 1)) - 1)).to_bytes(n, 'little')
    return b'\x0f' + struct.pack('<I', v)


def _move_ip2state(obj, o2, fsym, end, new):
    """The offsets in the function's own `$ip2state$` table: they move with the code."""
    for t in obj.symbols.values():
        if t['name'] != '$ip2state$' + fsym['name']:
            continue
        sec = o2.sections[t['sec'] - 1]
        later = [s['value'] for s in obj.symbols.values() if s['sec'] == t['sec'] and s['value'] > t['value']]
        if later:
            return
        d = sec['data']
        n, p = _fh4_read(d, t['value'])
        out, ip, last = _fh4_write(n), 0, 0
        for _ in range(n):
            delta, p = _fh4_read(d, p)
            state, p = _fh4_read(d, p)
            ip += delta
            now = new(fsym['value'] + ip) - fsym['value']
            out += _fh4_write(now - last) + _fh4_write(state)
            last = now
        sec['data'] = d[:t['value']] + out + b'\0' * max(0, len(d) - t['value'] - len(out))


# slots a code takes in an UNWIND_INFO, by operation (UWOP_ALLOC_LARGE, 1, takes 2 or 3 by its info)
_UNWIND_SLOTS = {0: 1, 2: 1, 3: 1, 4: 2, 5: 3, 8: 2, 9: 3, 10: 1}


def _move_unwind_codes(obj, o2, fsym, end, new):
    """The unwind codes of the function's .pdata entries, after a setup among the prologue's saves was taken out. A code
    holds the offset, from the entry's start, of the end of the instruction it describes (a late register save can stand
    well behind the frame's allocation), and the header holds the prologue's size: both move with the code before them.
    Only those bytes change, and what they come to is compared with the original's like all the rest."""
    done = set()
    for pi, sec in enumerate(obj.sections):
        if sec['name'] != '.pdata':
            continue
        at = {off: idx for off, idx, _ in sec['relocs']}
        for off in range(0, len(sec['data']) - 11, 12):
            if off not in at or off + 8 not in at or obj.symbols[at[off]]['sec'] != fsym['sec']:
                continue
            begin = obj.symbols[at[off]]['value'] + struct.unpack_from('<I', sec['data'], off)[0]
            if not fsym['value'] <= begin < end:
                continue
            x = obj.symbols[at[off + 8]]
            u = x['value'] + struct.unpack_from('<I', sec['data'], off + 8)[0]
            if x['sec'] <= 0 or (x['sec'], u) in done:
                continue
            done.add((x['sec'], u))
            d = bytearray(o2.sections[x['sec'] - 1]['data'])
            if u + 4 > len(d) or d[u] & 7 != 1:
                continue
            places, k = [u + 1], 0
            while k < d[u + 2]:
                p = u + 4 + 2 * k
                op, info = d[p + 1] & 15, d[p + 1] >> 4
                places.append(p)
                k += (2 if info == 0 else 3) if op == 1 else _UNWIND_SLOTS.get(op, 1)
            for p in places:
                if begin + d[p] <= end:
                    d[p] = new(begin + d[p]) - new(begin)
            o2.sections[x['sec'] - 1]['data'] = bytes(d)


# ---------------------------------------------------------------- the evidence

def scan(write=False, min_sites=20, max_set=0.02):
    img = Image(settings()['image'])
    tx = next(x for x in img.secs if x[0] == '.text')
    code = img.read(tx[1], tx[2])
    md = _md()
    fns = sorted((int(v, 16) - BASE, e['size']) for v, e in functions().items())
    sites = collections.defaultdict(list)
    for m in re.finditer(rb'\xe8(....)', code, re.S):
        a = tx[1] + m.start()
        t = a + 5 + struct.unpack('<i', m.group(1))[0]
        if tx[1] <= t < tx[1] + tx[2]:
            sites[t].append(a)
    starts = [s for s, _ in fns]
    out = {}
    names = functions()
    for t, calls in sites.items():
        if len(calls) < min_sites:
            continue
        setc = [0, 0, 0, 0]
        n = 0
        for a in calls:
            i = bisect.bisect_right(starts, a) - 1
            if i < 0 or a >= fns[i][0] + fns[i][1]:
                continue
            lo = max(fns[i][0], a - 64)
            insns = []
            # decode forward from the function start would be exact; from a-64 can start mid-instruction, so decode
            # from the function start when it is close, else accept the window
            st = fns[i][0] if a - fns[i][0] <= 512 else lo
            for ins in md.disasm(img.read(st, a + 5 - st), BASE + st):
                insns.append(ins)
            if not insns or insns[-1].address != BASE + a or insns[-1].mnemonic != 'call':
                continue
            n += 1
            for p in range(4):
                if written_in_block(insns, len(insns) - 1, p):
                    setc[p] += 1
        if n < min_sites:
            continue
        dropped = [p for p in range(4) if setc[p] <= max_set * n]
        # a parameter is only "dropped" if a later one is set at (nearly) every site: otherwise the callee may simply
        # take fewer arguments, or its callers pass their own arguments through
        last_set = max([p for p in range(4) if setc[p] >= 0.9 * n] or [-1])
        dropped = [p for p in dropped if p < last_set]
        # conservative: never rcx (often `this`, carried in from an earlier block), and every other parameter up to the
        # last one set must be set at (nearly) every site, so the gap is a hole in a full argument list
        dropped = [p for p in dropped if p > 0]
        if any(not (setc[q] >= 0.9 * n) for q in range(last_set + 1) if q not in dropped):
            dropped = []
        if dropped:
            out[va_key(BASE + t)] = dict(name=(names.get(va_key(BASE + t)) or {}).get('name') or '', dropped=dropped,
                                         sites=n, set_counts=setc)
    for k, v in sorted(out.items(), key=lambda kv: -kv[1]['sites']):
        print('%s %-40s sites %5d  set per arg %s  dropped %s' % (k, v['name'][:40], v['sites'], v['set_counts'],
                                                                  [p + 1 for p in v['dropped']]))
    print('%d callees with a dropped argument' % len(out))
    if write:
        # hand-reviewed entries (constants LTCG propagated into a callee with few call sites) are kept
        if os.path.exists(TABLE):
            for k, v in json.load(open(TABLE))['callees'].items():
                if v.get('manual'):
                    out[k] = v
        json.dump(dict(note='Callees whose parameters LTCG proved unused: their call sites never set these argument '
                            'registers (0-based: 0 = rcx, 1 = rdx, 2 = r8, 3 = r9). Written by tools/ltcg.py --scan '
                            '--write; match.py removes our setup of exactly these. Evidence: sites = call sites '
                            'decoded, set_counts = sites that set each register before the call. 4 and up are stack arguments ([rsp+0x20+8*(n-4)]).',
                       callees=out), open(TABLE, 'w'), indent=1)
        print('wrote %s' % os.path.relpath(TABLE, ROOT))


if __name__ == '__main__':
    ap = argparse.ArgumentParser()
    ap.add_argument('--scan', action='store_true')
    ap.add_argument('--write', action='store_true')
    ap.add_argument('--min-sites', type=int, default=20)
    a = ap.parse_args()
    if a.scan:
        scan(a.write, a.min_sites)
    else:
        ap.print_help()
