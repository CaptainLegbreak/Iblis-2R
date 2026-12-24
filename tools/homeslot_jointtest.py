#!/usr/bin/env python3
"""Checks the rule that moves saved registers and locals together (joint() in tools/homeslot.py) on made-up functions.

  homeslot_jointtest.py

Each case is a small function and a changed copy that stands for the original. homeslot_slottest.py runs what is accepted for
functions that reach the stack through rsp; here are the parts it doesn't have:
1. the home slots reached through rbp, through r11 in the epilogue and through a copy of rsp made at the start;
2. a local that the original keeps in the home of an unused fifth argument;
3. a load of a local of the frame into the saved register, which is no restore, and the same where it or the restore changed;
4. what must be refused in all of them.
"""
import os, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import *
import homeslot
from homeslot_slottest import INFO, RVA, Original, Unit

FRAME = 0x30                  # `sub rsp`; with `push rdi` the return address is at rsp + 0x38


def mem(op, reg, base, disp, wide=8):
    """op reg, [base+disp8]: base 4 is rsp, 5 rbp, 11 r11, 0 rax"""
    rex = 0x40 | (8 if wide == 8 else 0) | (4 if reg > 7 else 0) | (1 if base > 7 else 0)
    return (b'\x66' if wide == 2 else b'') + bytes([rex]) + op + bytes([0x40 | (reg & 7) << 3 | base & 7]) + (b'\x24' if base == 4 else b'') + struct.pack('<b', disp)


STORE, LOAD, LEA = b'\x89', b'\x8B', b'\x8D'
TOP = FRAME + 8               # rsp in the body, below the return address
CALL = b'\xE8\0\0\0\0'
RAX_RSP = b'\x48\x8B\xC4'


def record(prologue, saves):
    """The unwind record: `push rdi`, `sub rsp`, and {register: slot} saved before both."""
    codes = bytes([prologue, 2 | (FRAME // 8 - 1) << 4, prologue, 7 << 4])
    for reg, slot in saves.items():
        codes += bytes([5, 4 | reg << 4]) + struct.pack('<H', (TOP + 8 * slot) // 8)
    return bytes([1, prologue, len(codes) // 2, 0]) + codes


def plain(save, local, body=None):
    """rbx saved in slot `save`, rcx kept in slot `local`, both through rsp."""
    head = mem(STORE, 3, 4, 8 * save) + b'\x57' + bytes([0x48, 0x83, 0xEC, FRAME])
    mid = body(local) if body else mem(STORE, 1, 4, TOP + 8 * local) + CALL + mem(LOAD, 3, 4, TOP + 8 * local)
    return head + mid + mem(LOAD, 3, 4, TOP + 8 * save) + bytes([0x48, 0x83, 0xC4, FRAME]) + b'\x5F\xC3', record(len(head), {3: save})


def frame_load(save, at=0x20, back=None):
    """rbx saved in slot `save`; in the body rbx is loaded from a local of the fixed frame, `at` bytes above rsp. `back`: the
    last load of rbx, the restore, comes from there instead of the home slot."""
    head = mem(STORE, 3, 4, 8 * save) + b'\x57' + bytes([0x48, 0x83, 0xEC, FRAME])
    mid = mem(STORE, 1, 4, 0x20) + mem(STORE, 2, 4, 0x28) + CALL + mem(LOAD, 3, 4, at) + CALL
    return head + mid + mem(LOAD, 3, 4, TOP + 8 * save if back is None else back) + bytes([0x48, 0x83, 0xC4, FRAME]) + b'\x5F\xC3', record(len(head), {3: save})


def by_r11(save, local, tail=None):
    """The same with `lea r11, [rsp+30h]`, a restore through it and `mov rsp, r11` at the end."""
    head = mem(STORE, 3, 4, 8 * save) + b'\x57' + bytes([0x48, 0x83, 0xEC, FRAME])
    mid = mem(STORE, 1, 4, TOP + 8 * local) + CALL + mem(LOAD, 3, 4, TOP + 8 * local)
    end = mem(LEA, 11, 4, FRAME) + mem(LOAD, 3, 11, (TOP if tail is None else tail) - FRAME + 8 * save) + b'\x49\x8B\xE3\x5F\xC3'
    return head + mid + end, record(len(head), {3: save})


def by_rax(save, local, clobber=b''):
    """The save through a copy of rsp made at the start."""
    head = RAX_RSP + clobber + mem(STORE, 3, 0, 8 * save) + b'\x57' + bytes([0x48, 0x83, 0xEC, FRAME])
    mid = mem(STORE, 1, 4, TOP + 8 * local) + CALL + mem(LOAD, 3, 4, TOP + 8 * local)
    return head + mid + mem(LOAD, 3, 4, TOP + 8 * save) + bytes([0x48, 0x83, 0xC4, FRAME]) + b'\x5F\xC3', record(len(head), {3: save})


def by_rbp(save, local, use=b''):
    """The local through rbp, a frame register made by `lea rbp, [rsp+20h]` after the frame; rbp is saved in slot 1."""
    head = mem(STORE, 3, 4, 8 * save) + mem(STORE, 5, 4, 8) + b'\x57' + bytes([0x48, 0x83, 0xEC, FRAME])
    mid = mem(LEA, 5, 4, 0x20) + use + mem(STORE, 1, 5, TOP - 0x20 + 8 * local) + CALL + mem(LOAD, 3, 5, TOP - 0x20 + 8 * local)
    end = mem(LOAD, 3, 4, TOP + 8 * save) + mem(LOAD, 5, 4, TOP + 8) + bytes([0x48, 0x83, 0xC4, FRAME]) + b'\x5F\xC3'
    return head + mid + end, record(len(head), {3: save, 5: 1})


def flag(first):
    """A two-byte flag whose address goes to a call: `first` says what comes first."""
    def body(slot):
        at = TOP + 8 * slot
        take, write, read = mem(LEA, 0, 4, at), mem(STORE, 1, 4, at, 2), mem(LOAD, 1, 4, at)
        return {'write': write + take + CALL + read, 'address': take + write + CALL + read, 'read': read + write + take + CALL,
                'call': take + CALL + write + read}[first]
    return body


def main():
    fails, orig_image = [], None
    slot2 = lambda slot: mem(STORE, 1, 4, TOP + 8 * slot) + mem(LOAD, 1, 4, TOP + 40) + CALL + mem(LOAD, 3, 4, TOP + 8 * slot)
    cases = [
        ('through rsp', plain(2, 3), plain(3, 2), 0, True),
        ('through r11', by_r11(2, 3), by_r11(3, 2), 0, True),
        ('through r11, restored from another slot', by_r11(2, 3), by_r11(3, 2, TOP + 8), 0, False),
        ('through a copy of rsp', by_rax(2, 3), by_rax(3, 2), 0, True),
        ('through a register that no longer is one', by_rax(2, 3, b'\x48\x33\xC0'), by_rax(3, 2, b'\x48\x33\xC0'), 0, False),
        ('through rbp', by_rbp(2, 3), by_rbp(3, 2), 0, True),
        ('through rbp, copied to rcx', by_rbp(2, 3, b'\x48\x8B\xCD\x48\x03\xCD'), by_rbp(3, 2, b'\x48\x8B\xCD\x48\x03\xCD'), 0, False),
        ('a local of the frame loaded into the saved register', frame_load(2), frame_load(3), 0, True),
        ('that load from another local', frame_load(2), frame_load(3, 0x28), 0, False),
        ('that load is a restore on one side: it reads the home slot', frame_load(2), frame_load(3, TOP + 8 * 3), 0, False),
        ('the restore reads the frame instead of the home slot', frame_load(2), frame_load(3, back=0x28), 0, False),
        ('only the save moved, the restore stays in the old slot', frame_load(2), frame_load(3, back=TOP + 8 * 2), 0, False),
        ('only the save moved, the local stays in its slot', plain(2, 3), plain(3, 3), 0, False),
        ('unwind record of ours names another slot', (plain(2, 3)[0], plain(4, 3)[1]), plain(3, 2), 0, False),
        ('unwind record of the original names another slot', plain(2, 3), (plain(3, 2)[0], plain(4, 2)[1]), 0, False),
        ('fifth argument, written first', plain(3, 2, flag('write')), plain(2, 5, flag('write')), 5, True),
        ('fifth argument, address taken, then written', plain(3, 2, flag('address')), plain(2, 5, flag('address')), 5, True),
        ('fifth argument the source does not declare', plain(3, 2, flag('write')), plain(2, 5, flag('write')), 4, False),
        ('fifth argument, nothing known of the source', plain(3, 2, flag('write')), plain(2, 5, flag('write')), 0, False),
        ('fifth argument, read first', plain(3, 2, flag('read')), plain(2, 5, flag('read')), 5, False),
        ('fifth argument, given to a call before it is written', plain(3, 2, flag('call')), plain(2, 5, flag('call')), 5, False),
        ('fifth argument that our code reads', plain(3, 2, slot2), plain(2, 5, slot2), 5, False),
        ('our local in the fifth argument', plain(2, 5, flag('write')), plain(3, 2, flag('write')), 5, False),
        ('a saved register in the fifth argument', plain(2, 3), plain(5, 3), 5, False)]
    for what, (a, ia), (b, ib), params, want in cases:
        unit = Unit(a, ia)
        new, notes = homeslot.normalise(unit, unit.symbols[0], Original(b, ib), RVA + BASE, params)
        got = new is not None and new.sections[0]['data'] == b and new.sections[1]['data'] == ib
        if got != want or (new is None) != (not want):
            fails.append('%s: %s, expected %s (%s)' % (what, 'accepted' if new is not None else 'refused', 'accepted' if want else 'refused', '; '.join(notes)))
    if fails:
        print('\n'.join(fails))
        sys.exit(1)
    print('ok: %d cases, %d accepted and %d refused as they must be' % (len(cases), sum(c[4] for c in cases), sum(not c[4] for c in cases)))


if __name__ == '__main__':
    main()
