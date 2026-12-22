#!/usr/bin/env python3
"""The profile-guided (PGO) build of D2R.exe: the matcher's tolerance for what PGO and LTCG did to thread-safe statics.

The retail exe was built with /GL, /LTCG and profile-guided optimisation. Two things in it cannot come out of a unit
compiled on its own, and both sit in every function with a thread-safe function-local static (C++11 "magic static"):

  * The thread-local guard read. A unit reads the TLS slot through _tls_index:
        mov  ecx, [_tls_index]
        mov  rcx, [rax+rcx*8]
    LTCG knows an exe's own TLS index is 0 and folds it:
        mov  rcx, [rax]
  * Where the initialiser goes. A unit puts it after the rest of the function and jumps back:
        cmp  [$TSS0], eax ; jg INIT ; <rest> ... INIT: <initialiser> ; jmp <rest>
    In the retail exe the profile put it inline, on the fall-through:
        cmp  [$TSS0], eax ; jle REST ; <initialiser> ; REST: <rest>
    tools/match.py cannot run a profile, so it reproduces that layout from the object instead. Up to three movs that
    the scheduler put between the cmp and its branch stay where they are (tools/pgo_guardtest.py).

normalise() makes both changes to a copy of the object: it removes the _tls_index load and rewrites the slot read,
and moves each guard's initialiser block (from the guard's jg target to the jmp that returns to the fall-through)
right after the guard with the condition inverted, dropping the jmp. Every branch inside the function is laid out
again at its shortest form, as the compiler would. match.py tries it only after a plain compare has failed, and
only on a function that reads _tls_index or a $TSS guard, and records what it changed in the result.

A switch's jump table (a static $LNnn label after the code) is data: when the initialiser moves, the table goes back
at the next 4-byte boundary after the code, padded with 0x90, as the compiler places it (0x14083C0A0, 0x1408C72A0);
its entries are still compared. Owner-approved, 2026-12-22.

A function whose other branches the profile also reordered still differs after this; that is real PGO block
layout and is not reproduced here.
"""
import copy, os, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import *
import capstone
from capstone import x86

JCC_SHORT = {0x70 + c: c for c in range(16)}
REG64 = {x86.X86_REG_RAX: 0, x86.X86_REG_RCX: 1, x86.X86_REG_RDX: 2, x86.X86_REG_RBX: 3, x86.X86_REG_RSP: 4,
         x86.X86_REG_RBP: 5, x86.X86_REG_RSI: 6, x86.X86_REG_RDI: 7, x86.X86_REG_R8: 8, x86.X86_REG_R9: 9,
         x86.X86_REG_R10: 10, x86.X86_REG_R11: 11, x86.X86_REG_R12: 12, x86.X86_REG_R13: 13, x86.X86_REG_R14: 14,
         x86.X86_REG_R15: 15}
R32TO64 = {x86.X86_REG_EAX: x86.X86_REG_RAX, x86.X86_REG_ECX: x86.X86_REG_RCX, x86.X86_REG_EDX: x86.X86_REG_RDX,
           x86.X86_REG_EBX: x86.X86_REG_RBX, x86.X86_REG_ESI: x86.X86_REG_RSI, x86.X86_REG_EDI: x86.X86_REG_RDI,
           x86.X86_REG_R8D: x86.X86_REG_R8, x86.X86_REG_R9D: x86.X86_REG_R9, x86.X86_REG_R10D: x86.X86_REG_R10,
           x86.X86_REG_R11D: x86.X86_REG_R11}


def _md():
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
    md.detail = True
    return md


def _branch(ins):
    """(kind, condition) for a relative jmp/jcc: ('jmp', None) or ('jcc', 0..15); None for anything else."""
    b = bytes(ins.bytes)
    if b[0] == 0xEB or b[0] == 0xE9:
        return 'jmp', None
    if b[0] in JCC_SHORT:
        return 'jcc', JCC_SHORT[b[0]]
    if len(b) == 6 and b[0] == 0x0F and 0x80 <= b[1] <= 0x8F:
        return 'jcc', b[1] - 0x80
    return None


def _encode(kind, cc, rel, short):
    if kind == 'jmp':
        return bytes([0xEB, rel & 0xFF]) if short else b'\xE9' + struct.pack('<i', rel)
    return bytes([0x70 + cc, rel & 0xFF]) if short else bytes([0x0F, 0x80 + cc]) + struct.pack('<i', rel)


# MSVC's x64 padding nops by length (as the image has them: 4 + 9 for 13 bytes, a lone 6 for 6)
_NOP = {1: b'\x90', 2: b'\x66\x90', 3: b'\x0f\x1f\x00', 4: b'\x0f\x1f\x40\x00', 5: b'\x0f\x1f\x44\x00\x00',
        6: b'\x66\x0f\x1f\x44\x00\x00', 7: b'\x0f\x1f\x80\x00\x00\x00\x00',
        8: b'\x0f\x1f\x84\x00\x00\x00\x00\x00', 9: b'\x66\x0f\x1f\x84\x00\x00\x00\x00\x00',
        10: b'\x66\x66\x0f\x1f\x84\x00\x00\x00\x00\x00', 11: b'\x66\x66\x66\x0f\x1f\x84\x00\x00\x00\x00\x00'}


def _nops(n):
    """n bytes of padding: one nop up to 11 bytes, else a 4-byte nop and the rest."""
    if n == 0:
        return b''
    return _NOP[n] if n <= 11 else _NOP[4] + _NOP[n - 4]


def _mov_load(dst, base):
    """mov dst64, [base64] (no displacement), or None where the form needs a SIB byte or a displacement."""
    d, b = REG64[dst], REG64[base]
    if b & 7 in (4, 5):
        return None
    rex = 0x48 | (0x04 if d >= 8 else 0) | (0x01 if b >= 8 else 0)
    return bytes([rex, 0x8B, ((d & 7) << 3) | (b & 7)])


def _reallocate(insns, k, j, X, B, base, rel, obj, replaced, shift, notes, start):
    """With the index gone, LTCG gives its register to the rest of the guard read: where our slot load went to another
    register B, the original loads the slot into X (the index's register) and puts the TLS offset in B:
        ours  mov A32, SECREL ; mov B, [base+X*8] ; mov eax, [A+B]
        LTCG  mov B32, SECREL ; mov X, [base]     ; mov eax, [B+X]"""
    if B == X or j + 1 >= len(insns):
        return
    use = insns[j + 1]
    sec = [n for n in insns[k + 1:j] if any(rel.get(o, (0, ''))[1] == 'SECREL' for o in range(n.address, n.address + n.size))]
    if len(sec) != 1 or sec[0].mnemonic != 'mov' or sec[0].operands[0].type != x86.X86_OP_REG \
            or sec[0].operands[0].reg not in R32TO64:
        return
    a_ins = sec[0]
    A = R32TO64[a_ins.operands[0].reg]
    if use.mnemonic != 'mov' or len(use.operands) != 2 or use.operands[1].type != x86.X86_OP_MEM:
        return
    m = use.operands[1].mem
    if {m.base, m.index} != {A, B} or m.scale != 1 or m.disp != 0 or use.operands[0].reg not in R32TO64:
        return
    nb, nx, d = REG64[B], REG64[X], REG64[R32TO64[use.operands[0].reg]]
    if nb & 7 == 5 or nx == 4:
        return
    old_imm = next(o for o in range(a_ins.address, a_ins.address + a_ins.size) if o in rel) - a_ins.address
    mov_imm = (b'\x41' if nb >= 8 else b'') + bytes([0xB8 + (nb & 7)]) + bytes(a_ins.bytes[-4:])
    replaced[a_ins.address] = mov_imm
    shift[a_ins.address] = (len(mov_imm) - 4) - old_imm
    lo = _mov_load(X, base)
    if lo is None:
        return
    replaced[insns[j].address] = lo
    rex = 0x40 | (0x04 if d >= 8 else 0) | (0x02 if nx >= 8 else 0) | (0x01 if nb >= 8 else 0)
    replaced[use.address] = (bytes([rex]) if rex != 0x40 else b'') + bytes([0x8B, ((d & 7) << 3) | 4, ((nx & 7) << 3) | (nb & 7)])
    notes.append('gave the index register to the guard read at +%#x' % (a_ins.address - start))


def _epoch_pointer(insns, k, j, B, base, rel, replaced, removed, shift, notes, start, sym_name):
    """Two guards in one function share a pointer to the thread's epoch. With the index folded, LTCG adds the slot to the
    offset instead of loading it first, and the offset's own register is gone:
        ours  mov A32, SECREL ; mov B, [base+X*8] ; add B, A
        LTCG  mov B32, SECREL ; add B, [base]
    Only where A is not used again before it is written, and nothing between the two touches B. A call may take an
    argument register's value, except _Init_thread_header, whose one argument is in rcx."""
    at = next((q for q in range(j + 1, min(j + 4, len(insns))) if insns[q].mnemonic == 'add'), None)
    if at is None:
        return False
    add = insns[at]
    sec = [q for q in range(max(0, k - 3), j) if any(rel.get(o, (0, ''))[1] == 'SECREL'
                                                    for o in range(insns[q].address, insns[q].address + insns[q].size))]
    if len(sec) != 1 or insns[sec[0]].mnemonic != 'mov' or insns[sec[0]].operands[0].type != x86.X86_OP_REG \
            or insns[sec[0]].operands[0].reg not in R32TO64:
        return False
    a_ins = insns[sec[0]]
    A32 = a_ins.operands[0].reg
    A = R32TO64[A32]
    if add.mnemonic != 'add' or len(add.operands) != 2 or any(o.type != x86.X86_OP_REG for o in add.operands) \
            or add.operands[0].reg != B or add.operands[1].reg != A or A == B or B == base:
        return False
    # A is dead after the add: on every path it is written before it is read, or the function returns (A is not rax)
    where = {n.address: q for q, n in enumerate(insns)}
    todo, seen = [at + 1], set()
    while todo:
        q = todo.pop()
        if q in seen:
            continue
        seen.add(q)
        if q >= len(insns):
            return False
        n = insns[q]
        r, w = n.regs_access()
        if A in r or A32 in r:
            return False
        if A in w or A32 in w:
            continue
        if n.mnemonic == 'call':
            if REG64[A] in (0, 10, 11):
                continue        # clobbered
            if REG64[A] in (2, 8, 9) and n.operands[0].type == x86.X86_OP_IMM \
                    and sym_name(n) == '_Init_thread_header':
                continue        # clobbered too: the runtime's _Init_thread_header(int*) takes rcx and nothing else
            return False        # an argument register may be the call's argument
        if n.mnemonic == 'ret':
            if REG64[A] not in (1, 2, 8, 9, 10, 11):
                return False
            continue
        br = _branch(n)
        if br:
            if n.operands[0].imm not in where:
                return False
            todo.append(where[n.operands[0].imm])
            if br[0] == 'jmp':
                continue
        todo.append(q + 1)
    for n in insns[sec[0] + 1:j] + insns[j + 1:at]:
        r, w = n.regs_access()
        if B in r or B in w or (n.address > insns[j].address and (A in r or A32 in r or A in w or A32 in w or _branch(n) or n.mnemonic == 'call')):
            return False
    nb, ns = REG64[B], REG64[base]
    if ns & 7 in (4, 5):
        return False
    old_imm = next(o for o in range(a_ins.address, a_ins.address + a_ins.size) if o in rel) - a_ins.address
    mov_imm = (b'\x41' if nb >= 8 else b'') + bytes([0xB8 + (nb & 7)]) + bytes(a_ins.bytes[-4:])
    replaced[a_ins.address] = mov_imm
    shift[a_ins.address] = (len(mov_imm) - 4) - old_imm
    rex = 0x48 | (0x04 if nb >= 8 else 0) | (0x01 if ns >= 8 else 0)
    replaced[insns[j].address] = bytes([rex, 0x03, ((nb & 7) << 3) | (ns & 7)])
    removed.add(add.address)
    notes.append('added the TLS slot to the epoch\'s offset at +%#x' % (a_ins.address - start))
    return True


def _epilogue(insns, k, relocs_in):
    """The instructions from insns[k] when they are only an epilogue (add rsp / pop, then ret), else None."""
    out = []
    for ins in insns[k:k + 10]:
        if relocs_in(ins):
            return None
        out.append(ins)
        if ins.mnemonic == 'ret':
            return out
        if not (ins.mnemonic == 'pop' or (ins.mnemonic == 'add' and ins.op_str.startswith('rsp,'))):
            return None
    return None


def interesting(obj, fsym):
    """Does the function read _tls_index or a thread-safe static's $TSS guard?"""
    sec = obj.sections[fsym['sec'] - 1]
    names = {obj.symbols[i]['name'] for _, i, _ in sec['relocs'] if i in obj.symbols}
    return '_tls_index' in names or any('$TSS' in n for n in names)


def normalise(obj, fsym, bare=False):
    """A copy of `obj` with the function `fsym` laid out as the PGO/LTCG build has it. Returns (new obj, [notes]) or
    (None, [reason])."""
    sec_i = fsym['sec'] - 1
    sec = obj.sections[sec_i]
    data = sec['data']
    later = [s['value'] for s in obj.symbols.values() if s['sec'] == fsym['sec'] and s['type'] == 0x20 and s['value'] > fsym['value']]
    end = min(later) if later else len(data)
    start = fsym['value']
    # a switch's jump table sits after the code at a static label ($LNnn), aligned to 4 by padding: the table is data,
    # laid out again after the moved code at the next 4-byte boundary, as the compiler places it
    labels = sorted(s['value'] for s in obj.symbols.values() if s['sec'] == fsym['sec'] and s['type'] == 0
                    and s.get('cls') == 3 and start < s['value'] < end and s['name'].startswith('$LN'))
    tbl = labels[0] if labels else None
    code_end = tbl if tbl is not None else end
    insns = list(_md().disasm(data[start:code_end], start))
    if not insns or insns[-1].address + insns[-1].size != code_end:
        return None, ['the function does not disassemble to its end (a jump table inside it?)']
    if tbl is not None:
        while insns and insns[-1].mnemonic in ('nop', 'int3') and not any(start <= o < code_end and insns[-1].address <= o < insns[-1].address + insns[-1].size for o, _, _ in sec['relocs']):
            insns.pop()     # the padding before the table
    rel = {}
    for off, idx, kind in sec['relocs']:
        if start <= off < end:
            rel[off] = (idx, kind)
    by_addr = {ins.address: ins for ins in insns}
    idx_of = {ins.address: k for k, ins in enumerate(insns)}

    def relocs_in(ins):
        return [rel[o] for o in range(ins.address, ins.address + ins.size) if o in rel]

    def sym_name(ins):
        r = relocs_in(ins)
        return obj.symbols[r[0][0]]['name'] if r and r[0][0] in obj.symbols else None

    notes = []
    behind = {}                 # a guard's fall-through -> the guard's branch
    removed, replaced, shift = set(), {}, {}
    # 1. the _tls_index read folded to 0
    for k, ins in enumerate(insns):
        if ins.mnemonic != 'mov' or sym_name(ins) != '_tls_index' or len(ins.operands) != 2 \
                or ins.operands[0].type != x86.X86_OP_REG or ins.operands[0].reg not in R32TO64:
            continue
        r64 = R32TO64[ins.operands[0].reg]
        for j in range(k + 1, min(k + 5, len(insns))):
            n = insns[j]
            ops = n.operands
            if n.mnemonic == 'mov' and len(ops) == 2 and ops[0].type == x86.X86_OP_REG and ops[1].type == x86.X86_OP_MEM \
                    and ops[1].mem.index == r64 and ops[1].mem.scale == 8 and ops[1].mem.disp == 0 and ops[0].reg in REG64 \
                    and ops[1].mem.base in REG64 and ops[1].mem.segment == 0:
                b = _mov_load(ops[0].reg, ops[1].mem.base)
                if b is None:
                    break
                removed.add(ins.address)
                replaced[n.address] = b
                notes.append('folded _tls_index to 0 at +%#x' % (ins.address - start))
                if not _epoch_pointer(insns, k, j, ops[0].reg, ops[1].mem.base, rel, replaced, removed, shift, notes, start, sym_name):
                    _reallocate(insns, k, j, r64, ops[0].reg, ops[1].mem.base, rel, obj, replaced, shift, notes, start)
                break
            regs_r, regs_w = n.regs_access()
            if r64 in regs_r or r64 in regs_w or ins.operands[0].reg in regs_r or ins.operands[0].reg in regs_w:
                break
    # 2. each guard's initialiser moved inline
    order = [ins.address for ins in insns if ins.address not in removed]
    target = {}       # branch address -> its (possibly new) target
    cond = {}         # jcc address -> its (possibly inverted) condition
    for ins in insns:
        br = _branch(ins)
        if br and not relocs_in(ins):
            target[ins.address] = ins.operands[0].imm
            cond[ins.address] = br[1]
    dropped = {}      # a dropped jmp's address -> where it went
    inits = set()     # where each initialiser stood
    synth = {}        # an instruction made here (a copied epilogue) -> its bytes
    for k, ins in enumerate(insns):
        if ins.mnemonic != 'cmp' or k + 1 >= len(insns):
            continue
        # the scheduler may put up to three movs between the compare and its branch (0x14053A910 loads a register there): a mov
        # changes no flag, and it stays where it is, so it runs on both paths with either layout
        at = k + 1
        while at < min(k + 4, len(insns) - 1) and insns[at].mnemonic == 'mov':
            at += 1
        jg = insns[at]
        br = _branch(jg)
        if not br or br[0] != 'jcc' or br[1] != 0xF or relocs_in(jg):     # 0xF: jg
            continue
        if not (sym_name(ins) or '').count('$TSS'):
            # the guard's value was already in a register (two guards on one static): known by where the jg goes,
            #     lea rcx, [$TSS] ; call _Init_thread_header
            q = idx_of.get(target[jg.address])
            if q is None or q + 1 >= len(insns) or '$TSS' not in (sym_name(insns[q]) or '') or insns[q].mnemonic != 'lea' \
                    or not (sym_name(insns[q + 1]) or '').startswith('_Init_thread_header'):
                continue
        B = jg.address + jg.size
        T = target[jg.address]
        if T <= B or T not in by_addr:
            continue
        # the initialiser runs from T to its first unconditional exit: a jmp back to B (dropped once it is inline),
        # or a block that leaves the function (ret, or a relocated tail jump such as `jmp _Init_thread_footer`)
        J, back = None, False
        for n in insns[idx_of[T]:]:
            nb = _branch(n)
            if nb and nb[0] == 'jmp':
                J, back = n.address, target.get(n.address) == B
                if not back and n.address in target:
                    J = None        # a jmp elsewhere inside the function: not a shape this handles
                break
            if n.mnemonic == 'ret' or (n.mnemonic == 'jmp' and relocs_in(n)):
                J = n.address
                break
        if J is None:
            continue
        cold = [a for a in order if T <= a <= J]
        if any(not (T <= src <= J) and T < t <= J for src, t in target.items() if src != jg.address):
            continue    # something else jumps into the initialiser: leave it
        i_jg, i_B, i_T = order.index(jg.address), order.index(B), order.index(T)
        moved = [a for a in cold if not (back and a == J)]
        # the initialiser ends `call _Init_thread_footer ; jmp B` and B is only the epilogue: the profile-built code
        # copies the epilogue and tail-calls the footer instead (`add rsp, N ; jmp _Init_thread_footer`)
        epi = _epilogue(insns, idx_of[B], relocs_in) if back else None
        if epi and len(moved) >= 1 and by_addr[moved[-1]].mnemonic == 'call' and bytes(by_addr[moved[-1]].bytes)[0] == 0xE8 \
                and relocs_in(by_addr[moved[-1]]) and (sym_name(by_addr[moved[-1]]) or '').startswith('_Init_thread_footer'):
            call = moved[-1]
            keys = []
            for e in epi[:-1]:          # the stack adjustment and pops, not the ret
                key = ('dup', call, e.address)
                synth[key] = bytes(e.bytes)
                keys.append(key)
            replaced[call] = b'\xE9' + bytes(by_addr[call].bytes[1:])
            moved = moved[:-1] + keys + [call]
            notes.append('copied the epilogue and tail-called _Init_thread_footer at +%#x' % (call - start))
        order = order[:i_jg + 1] + moved + order[i_B:i_T] + order[i_T + len(cold):]
        cond[jg.address] = 0xE                                                  # jle
        behind[B] = jg.address
        target[jg.address] = B
        if back:
            dropped[J] = B
        inits.add(T)
        notes.append('moved the static guard\'s initialiser inline at +%#x (%d bytes)' % (jg.address - start, J - T))
    if not notes:
        return None, ['no folded TLS read or guard layout to change']
    for a, t in list(target.items()):
        while t in dropped:
            t = dropped[t]
        target[a] = t
    order = [a for a in order if a not in dropped]

    # loop-head padding: the compiler pads a branch target to 16 bytes with multi-byte nops. Moving the initialiser
    # moves the loop heads, so the padding is worked out again for the new position (none where it lands aligned)
    heads = set(target.values())
    pad_first = {}    # first nop of a padding run -> the addresses of the run
    run = []
    for a in order:
        ins = by_addr.get(a) if not isinstance(a, tuple) else None
        if ins is not None and ins.mnemonic == 'nop' and not relocs_in(ins) and a not in replaced:
            run.append(a)
            continue
        if run and a in heads:
            pad_first[run[0]] = run
        run = []
    pad_rest = {x for r in pad_first.values() for x in r[1:]}
    pad_size = {}
    # a loop head without padding in the unit build either landed on 16 bytes or would have cost too many; at its new
    # place it can cost few. With `bare` those are padded where one nop does it (match.py tries this only after the
    # plain layout differs)
    bare_heads = {}
    if bare:
        place = {a: i for i, a in enumerate(order)}
        back = {t for a, t in target.items() if a in place and t in place and place[t] <= place[a]}
        prev = None
        for a in order:
            if a in back and not isinstance(a, tuple) and a > start and prev not in pad_rest \
                    and prev not in pad_first:
                bare_heads[a] = 0
            prev = a
        if not bare_heads:
            return None, ['no loop head without padding']

    # lay out: every intra-function branch at its shortest, repeated until the sizes settle
    short = {a: True for a in order if a in target}
    while True:
        pos, at = {}, start
        for a in order:
            if a in bare_heads:
                bare_heads[a] = (-at) % 16 if (-at) % 16 <= 11 else 0
                at += bare_heads[a]
            pos[a] = at
            if a in pad_first:
                pad_size[a] = (-at) % 16
                at += pad_size[a]
            elif a in pad_rest:
                pass
            elif a in target:
                at += 2 if short[a] else (5 if _branch(by_addr[a])[0] == 'jmp' else 6)
            elif a in synth:
                at += len(synth[a])
            else:
                at += len(replaced.get(a, b'')) or by_addr[a].size
        new_end = at
        changed = False
        for a in order:
            if a in target and short[a]:
                d = pos[target[a]] - (pos[a] + 2) if target[a] in pos else None
                if d is None:
                    return None, ['a branch leaves the function at +%#x' % (a - start)]
                if not -128 <= d < 128:
                    short[a] = False
                    changed = True
        if not changed:
            break

    code_new_end = new_end
    tbl_new = (code_new_end + 3) & ~3 if tbl is not None else None
    if tbl is not None:
        new_end = tbl_new + (end - tbl)

    def new(off):
        if off >= end:
            return off - end + new_end
        if tbl is not None and off >= tbl:
            return off - tbl + tbl_new
        if tbl is not None and insns and off >= insns[-1].address + insns[-1].size:
            return code_new_end
        if off < start:
            return off
        a = off
        while a not in by_addr:
            a -= 1
        if a in dropped:
            return pos[dropped[a]]
        if a in removed:
            nxt = [b for b in order if not isinstance(b, tuple) and b > a]
            return pos[nxt[0]] if nxt else new_end
        return pos[a] + (off - a) + shift.get(a, 0)

    out = bytearray(data[:start])
    relaid_pads = False
    for a in order:
        ins = by_addr.get(a)
        if bare_heads.get(a):
            out += _nops(bare_heads[a])
            relaid_pads = True
        if a in pad_first:
            ours = sum(by_addr[x].size for x in pad_first[a])
            if ours == pad_size[a]:
                out += b''.join(bytes(by_addr[x].bytes) for x in pad_first[a])
            else:
                out += _nops(pad_size[a])
                relaid_pads = True
        elif a in pad_rest:
            pass
        elif a in target:
            kind = _branch(ins)[0]
            sz = 2 if short[a] else (5 if kind == 'jmp' else 6)
            out += _encode(kind, cond[a], pos[target[a]] - (pos[a] + sz), short[a])
        elif a in synth:
            out += synth[a]
        elif a in replaced:
            out += replaced[a]
        else:
            out += bytes(ins.bytes)
    if tbl is not None:
        out += b'\x90' * (tbl_new - code_new_end) + data[tbl:end]
        if (tbl_new - code_new_end) != (tbl - (insns[-1].address + insns[-1].size)):
            notes.append('aligned the jump table at +%#x to 4 bytes again' % (tbl_new - start))
    out += data[end:]
    if relaid_pads:
        notes.append('padded the loop heads again for their new place')
    o2 = copy.copy(obj)
    o2.sections = [dict(s) for s in obj.sections]
    o2.symbols = {i: dict(s) for i, s in obj.symbols.items()}
    s2 = o2.sections[sec_i]
    s2['data'] = bytes(out)
    gone = removed | set(dropped)

    def inside_gone(off):
        if tbl is not None and off >= tbl:
            return False        # the jump table's entries: data, kept
        a = off
        while a not in by_addr:
            a -= 1
        return a in gone

    s2['relocs'] = [(new(off), idx, kind) for off, idx, kind in sec['relocs']
                    if not (start <= off < end and inside_gone(off))]
    for s in o2.symbols.values():
        if s['sec'] == fsym['sec'] and s['value'] >= start:
            s['value'] = new(s['value'])
    # references from other sections into this one (the .pdata end): the addend sits in the field. An unwind region that
    # begins or ends at the guard's fall-through splits there because the guard's block ends: it stays behind the branch,
    # not with the code the branch now skips to
    def boundary(off, section):
        g = behind.get(off) if section == '.pdata' else None
        return new(off) if g is None else pos[g] + (2 if short[g] else 6)

    for si, sx in enumerate(o2.sections):
        if si == sec_i:
            continue
        d = bytearray(sx['data'])
        ch = False
        for off, idx, kind in sx['relocs']:
            t = obj.symbols.get(idx)
            if not t or t['sec'] != fsym['sec'] or kind not in ('ADDR32NB', 'ADDR64', 'REL32'):
                continue
            n = 8 if kind == 'ADDR64' else 4
            a = struct.unpack_from('<q' if n == 8 else '<i', d, off)[0]
            na = boundary(t['value'] + a, sx['name']) - new(t['value'])
            if na != a:
                struct.pack_into('<q' if n == 8 else '<i', d, off, na)
                ch = True
        if ch:
            sx['data'] = bytes(d)
    _merge_unwind(o2, fsym, notes, {new(t) for t in inits})
    return o2, notes


def _merge_unwind(o2, fsym, notes, moved):
    """Drop an unwind entry whose code now lies inside another entry of the function with the same unwind info: a
    static's initialiser had its own entry only because it stood away from the code whose saves it shares."""
    def info(sx, off):
        r = [x for x in sx['relocs'] if x[0] == off + 8][0]
        x = o2.symbols[r[1]]
        a = x['value'] + struct.unpack_from('<i', sx['data'], off + 8)[0]
        xs = o2.sections[x['sec'] - 1]
        n = 4 + 2 * ((xs['data'][a + 2] + 1) & ~1) + (12 if xs['data'][a] >> 3 & 4 else 0)
        rel = []
        for ro, idx, kind in xs['relocs']:
            if a <= ro < a + n:
                t = o2.symbols[idx]
                rel.append((ro - a, kind, t['sec'], t['value'] + struct.unpack_from('<i', xs['data'], ro)[0]))
        b = bytearray(xs['data'][a:a + n])
        b[1] = 0        # the prologue's size and offsets: the initialiser starts with the saves already made
        k = 0
        while k < b[2]:
            op, arg = b[5 + 2 * k] & 15, b[5 + 2 * k] >> 4
            b[4 + 2 * k] = 0
            k += {1: 3 if arg else 2, 4: 2, 5: 3, 8: 2, 9: 3}.get(op, 1)
        for ro, _k, _s, _v in rel:
            b[ro:ro + 4] = bytes(4)
        return bytes(b), tuple(sorted(rel))

    ents = []
    for si, sx in enumerate(o2.sections):
        if sx['name'] != '.pdata':
            continue
        at = {off: idx for off, idx, _k in sx['relocs']}
        for off in sorted(at):
            t = o2.symbols[at[off]]
            if off % 12 or t['sec'] != fsym['sec'] or off + 4 not in at or off + 8 not in at:
                continue
            e = o2.symbols[at[off + 4]]
            ents.append((t['value'] + struct.unpack_from('<i', sx['data'], off)[0],
                         e['value'] + struct.unpack_from('<i', sx['data'], off + 4)[0], si, off))
    for b, e, si, off in ents:
        for b2, e2, si2, off2 in ents:
            if (si, off) != (si2, off2) and b in moved and b2 < b < e2 \
                    and info(o2.sections[si], off) == info(o2.sections[si2], off2):
                sx = o2.sections[si]
                sx['relocs'] = [r for r in sx['relocs'] if not off <= r[0] < off + 12]
                notes.append('the initialiser at +%#x shares the unwind entry around it' % (b - fsym['value']))
                break
