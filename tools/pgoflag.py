#!/usr/bin/env python3
"""The first test of a run-once function in the profile-guided build: the matcher's tolerance for one instruction's place.

A function that begins with `if (already_here) return;` and later makes conditional temporaries (protobuf's generated
AddDesc functions, whose GOOGLE_CHECK makes a LogMessage) also clears the compiler's own "which temporaries exist"
flag at its start. The compiler keeps 0 in one register, copies it to the flag's register, stores it to the flag's
slot, and compares the static with 0. Compiled on its own or with plain /GL + /LTCG, the compare comes last and reads
the flag's register, which it knows to be 0. In a profile-guided build the compare comes first and reads the zero register:

        a unit on its own               the image, and any /LTCG /USEPROFILE build
        xor r14d, r14d                  xor r14d, r14d
        mov esi, r14d                   cmp byte [already_here], r14b
        mov [rbp-60h], r14d             mov esi, r14d
        cmp byte [already_here], sil    mov [rbp-60h], r14d
        jne ...                         jne ...

This was reproduced, not guessed (2026-12-21): the same source through the 16.9 toolset's own /GENPROFILE and /USEPROFILE
gives the second form when the function never ran in training or ran 1, 3 or 100 times (in two other runs the compare
came between the two moves). Plain /GL + /LTCG gives the first form, and so did some 60 shapes of the source. All 161
functions of the image that start this way have the second form.

normalise() accepts exactly that: the three instructions side by side, before any branch and with no branch into them;
the zero register set by `xor z, z` before them in the same straight line and not written since; the compare's register
in our code the low byte of the register just copied from the zero register, in the image the low byte of the zero
register; the two moves byte for byte the same. The compared address is still checked afterwards like any other. The
moves write a register and a stack slot, never the flags or the static, so both orders do the same thing.
"""
import copy, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import *
import capstone
from capstone import x86

FIRST = 24      # the pattern sits in the prologue's first instructions


def _low(md, name):
    """The 32-bit name of the register an 8-bit register belongs to."""
    old = {'al': 'eax', 'bl': 'ebx', 'cl': 'ecx', 'dl': 'edx', 'sil': 'esi', 'dil': 'edi', 'bpl': 'ebp'}
    return old.get(name) or (name[:-1] + 'd' if name.startswith('r') and name.endswith('b') else None)


def _flag_store(md, i, regs):
    return i.mnemonic == 'mov' and i.operands[0].type == x86.X86_OP_MEM and i.operands[0].size == 4 \
        and i.operands[0].mem.base in (x86.X86_REG_RBP, x86.X86_REG_RSP) and not i.operands[0].mem.index \
        and i.operands[1].type == x86.X86_OP_REG and md.reg_name(i.operands[1].reg) in regs


def _copy(md, i):
    """(to, from) of a 32-bit register move, else None."""
    if i.mnemonic == 'mov' and len(i.operands) == 2 and all(o.type == x86.X86_OP_REG and o.size == 4 for o in i.operands):
        return md.reg_name(i.operands[0].reg), md.reg_name(i.operands[1].reg)
    return None


def _static_test(md, i):
    """The 8-bit register a `cmp byte [rip+x], reg` compares with, else None."""
    if i.mnemonic == 'cmp' and i.operands[0].type == x86.X86_OP_MEM and i.operands[0].size == 1 \
            and i.operands[0].mem.base == x86.X86_REG_RIP and i.operands[1].type == x86.X86_OP_REG:
        return md.reg_name(i.operands[1].reg)
    return None


def normalise(obj, fsym, img, va):
    """A copy of `obj` with the first test of `fsym` where the image has it. (new obj, [notes]) or (None, [reason])."""
    sec_i = fsym['sec'] - 1
    sec = obj.sections[sec_i]
    data, start = sec['data'], fsym['value']
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
    md.detail = True
    ours = list(md.disasm(data[start:start + 200], 0, FIRST))
    orig = {i.address: i for i in md.disasm(img.read(va - BASE, 200), 0, FIRST)}
    zero = set()        # registers holding 0 in this straight line
    for k, i in enumerate(ours):
        if any(i.group(g) for g in (capstone.CS_GRP_CALL, capstone.CS_GRP_JUMP, capstone.CS_GRP_RET)):
            break
        if k + 3 < len(ours) and zero:
            three = ours[k:k + 3]
            c = _copy(md, three[0]) or _copy(md, three[1])
            stores = [m for m in three[:2] if c and _flag_store(md, m, c)]
            if c and c[1] in zero and c[0] != c[1] and len(stores) == 1 and _static_test(md, three[2]) \
                    and _low(md, _static_test(md, three[2])) == c[0] \
                    and three[3 - 1].address + three[2].size == ours[k + 3].address and ours[k + 3].mnemonic in ('jne', 'je'):
                theirs, a = [], i.address
                for _ in range(3):
                    if a not in orig:
                        return None, ['the sides fall out of step']
                    theirs.append(orig[a])
                    a += orig[a].size
                t, test = theirs[0], three[2]
                if not _static_test(md, t) or _low(md, _static_test(md, t)) != c[1] or t.size != test.size \
                        or [bytes(x.bytes) for x in theirs[1:]] != [bytes(x.bytes) for x in three[:2]]:
                    return None, ['the image does not have the same three instructions with the test first']
                if stores[0] is three[0] and md.reg_name(stores[0].operands[1].reg) == c[0]:
                    return None, ['the flag is stored before it is set']
                rel = test.size - 4
                if test.disp_offset != rel:
                    return None, ['a test with an immediate']
                at = {start + test.address + rel: start + i.address + rel}
                for off, idx, kind in sec['relocs']:
                    if start + i.address <= off < start + test.address + test.size and off not in at:
                        return None, ['another relocated field in the run']
                field = data[start + test.address + rel:start + test.address + test.size]
                new = bytes(t.bytes[:rel]) + field + b''.join(bytes(x.bytes) for x in three[:2])
                o2 = copy.copy(obj)
                o2.sections = [dict(s) for s in obj.sections]
                o2.symbols = {j: dict(s) for j, s in obj.symbols.items()}
                s2 = o2.sections[sec_i]
                s2['data'] = data[:start + i.address] + new + data[start + i.address + len(new):]
                s2['relocs'] = [(at.get(off, off), idx, kind) for off, idx, kind in sec['relocs']]
                return o2, ['the run-once test at +%#x before the temporaries\' flag is cleared, as the profile-guided build has it'
                            % i.address]
        if i.mnemonic == 'xor' and i.operands[0].type == x86.X86_OP_REG and i.operands[1].type == x86.X86_OP_REG \
                and i.operands[0].reg == i.operands[1].reg and i.operands[0].size == 4:
            zero.add(md.reg_name(i.operands[0].reg))
        else:
            zero -= {md.reg_name(r) for r in i.regs_access()[1]}
            zero -= {n for n in zero for r in i.regs_access()[1] if _same(md, r, n)}
    return None, ['no such run']


def _same(md, reg, name32):
    n = md.reg_name(reg)
    if n == name32:
        return True
    if name32.startswith('r'):
        return n.rstrip('dwb') == name32.rstrip('d')
    return n in ('r' + name32[1:], name32[1:], name32[1] + 'l', name32[1] + 'h', name32[1:] + 'l')
