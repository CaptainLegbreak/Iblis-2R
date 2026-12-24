#!/usr/bin/env python3
"""Checks that the home-slot pass (tools/homeslot.py) follows r11 only while it is a known copy of rsp.

  homeslot_r11test.py

A function that saves rbx through r11 (`mov r11, rsp; mov [r11+8], rbx`) and an original that uses another home slot must be
accepted, also when the epilogue restores through r11. Every changed case must be refused: r11 written, a call or a jump's target
before the save, a restore from another slot, and another access to a slot that moves, through r11 or rsp, by a save or a local.
"""
import os, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import homeslot
from homeslot_slottest import Original, RVA, Unit
from common import BASE

FRAME = 0x28


def build(slot, before=b'', body=b'', back='rsp', restore=None):
    restore = slot if restore is None else restore
    code = b'\x4C\x8B\xDC' + before + b'\x49\x89\x5B' + bytes([slot])                  # mov r11, rsp; mov [r11+slot], rbx
    at_save = len(code)
    code += b'\x48\x83\xEC' + bytes([FRAME])                                              # sub rsp, FRAME
    prologue = len(code)
    code += body
    if back == 'rsp':
        code += b'\x48\x8B\x5C\x24' + bytes([restore + FRAME])                            # mov rbx, [rsp+..]
    else:
        code += b'\x4C\x8D\x5C\x24' + bytes([FRAME]) + b'\x49\x8B\x5B' + bytes([restore])  # lea r11, [rsp+FRAME]; mov rbx, [r11+slot]
    code += b'\x48\x83\xC4' + bytes([FRAME]) + b'\xC3'
    info = bytes([prologue, 2 | (FRAME // 8 - 1) << 4]) + bytes([at_save, 4 | 3 << 4]) + struct.pack('<H', (slot + FRAME) // 8)
    return code, bytes([1, prologue, len(info) // 2, 0]) + info


def judge(ours, theirs):
    unit = Unit(*ours)
    new, notes = homeslot.normalise(unit, unit.symbols[0], Original(*theirs), RVA + BASE)
    if new is None:
        return False, notes[0]
    assert new.sections[0]['data'] == theirs[0] and new.sections[1]['data'] == theirs[1], 'accepted, but not the original'
    return True, notes[0]


CASES = [
    # name, accepted, arguments of both sides, arguments of the original only
    ('a save through r11', True, {}, {}),
    ('restored through r11 too', True, dict(back='r11'), {}),
    ('other slots used through r11', True, dict(body=b'\x49\x89\x4B\x18'), {}),                    # mov [r11+18h], rcx
    ('r11 written before the save', False, dict(before=b'\x4C\x8B\xD8'), {}),                       # mov r11, rax
    ('a call before the save', False, dict(before=b'\xE8\0\0\0\0'), {}),
    ('the save is where a jump goes', False, dict(before=b'\x85\xC0\x74\x00'), {}),                 # test eax, eax; je +0
    ('restored from the old slot', False, {}, dict(restore=8)),
    ('the new slot written through r11', False, dict(body=b'\x49\x89\x4B\x10'), {}),               # mov [r11+10h], rcx
    ('the old slot written through r11', False, dict(body=b'\x49\x89\x4B\x08'), {}),
    ('half of the new slot written through r11', False, dict(body=b'\x41\x89\x4B\x14'), {}),       # mov [r11+14h], ecx
    ('the new slot written through rsp', False, dict(body=b'\x48\x89\x4C\x24\x38'), {}),           # mov [rsp+38h], rcx
    ('the address of the new slot taken', False, dict(body=b'\x49\x8D\x4B\x10'), {}),              # lea rcx, [r11+10h]
]


def local(slot, reach):
    """A local in a home slot, and an access through r11 to the slot at `reach`."""
    code = b'\x4C\x8B\xDC\x48\x83\xEC' + bytes([FRAME]) + b'\x49\x89\x4B' + bytes([reach]) + b'\x48\x89\x54\x24' + bytes([slot + FRAME])
    code += b'\x48\x8B\x44\x24' + bytes([slot + FRAME]) + b'\x48\x83\xC4' + bytes([FRAME]) + b'\xC3'
    return code, bytes([1, 7, 1, 0, 7, 2 | (FRAME // 8 - 1) << 4, 0, 0])


def main():
    fails = 0
    for name, want, both, other in CASES:
        got, why = judge(build(8, **both), build(16, **dict(both, **other)))
        if got != want:
            print('FAIL: %s: %s (%s)' % (name, 'accepted' if got else 'refused', why))
            fails += 1
    for name, want, reach in (('a local, r11 elsewhere', True, 0x20), ('a local, r11 on its slot', False, 0x08), ('a local, r11 on its new slot', False, 0x10)):
        got, why = judge(local(8, reach), local(16, reach))
        if got != want:
            print('FAIL: %s: %s (%s)' % (name, 'accepted' if got else 'refused', why))
            fails += 1
    if fails:
        sys.exit(1)
    print('ok: a save through r11 in another home slot is accepted; every changed case fails')


if __name__ == '__main__':
    main()
