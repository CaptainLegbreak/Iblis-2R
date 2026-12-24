#!/usr/bin/env python3
"""Checks the home-slot pass on a real function that keeps a pushed register in a home slot (tools/homeslot.py _saves()).

  homeslot_pushedtest.py

0x1407E32A0 pushes rbx, rbp, rsi, rdi and r14 and has two locals in home slots, one stored with `mov [rsp+0x50], rbx`. A unit
puts both in other slots.
1. The right source: EQUAL, by moving the two locals.
2. Must fail: the same when the unwind records aren't looked at.
3. Must fail, with the original's unwind record changed: rbx or rsi saved in a slot instead of pushed, no push of rbx, a
   version or a code that isn't known, a chained parent.
4. Must fail, with the original's code changed: one of the seven accesses to a moved slot in another one, another register
   stored.
The made-up functions are in homeslot_slottest.py, part 3.
"""
import os, struct, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from common import *
import homeslot
import match

VA = 0x1407E32A0
SRC = os.path.join(HERE, 'homeslot_tests', 'pushed_%X.cpp' % VA)
img = Image(settings()['image'])
plain_read, saves = img.read, homeslot._saves
patch, fails, notes, normalise = {}, [], [], homeslot.normalise


def read(rva, n):
    b = bytearray(plain_read(rva, n))
    for at, v in patch.items():
        if rva <= at < rva + n:
            b[at - rva] = v
    return bytes(b)


def noted(obj, fsym, img, va, *more):
    out = normalise(obj, fsym, img, va, *more)
    notes.append(out[1])
    return out


img.read, homeslot.normalise = read, noted


def expect(name, status, changes=None):
    patch.clear()
    patch.update(changes or {})
    r = match.run(va_key(VA), SRC, img, log=False)
    # INCONSISTENT: the bytes are equal and only a name or prototype differs from the verified tree's, which may change
    got = 'EQUAL' if r['status'] == 'INCONSISTENT' else r['status']
    if got != status:
        fails.append('%s: %s %s' % (name, got, ' '.join(r['problems'])[:300]))


F = VA - BASE
begin, end, info = img.unwind(F)
code, head = plain_read(F, end - begin), plain_read(info, 16)
assert head[2] == 6 and head[14:16] == b'\x02\x30' and head[10:12] == b'\x04\x60', 'the original is not what this test was written for'
STORE = code.index(b'\x48\x89\x5c\x24\x50')
moved = [i + 4 for i in range(len(code) - 4) if code[i] in (0x48, 0x4C) and code[i + 1] in (0x89, 0x8B, 0x8D) and code[i + 3] == 0x24 and
         code[i + 2] & 0xC7 == 0x44 and code[i + 4] in (0x50, 0x68)]
assert len(moved) == 7, 'expected seven accesses to the two slots, got %d' % len(moved)

expect('1', 'EQUAL')
if not any('+0x10 -> +0x8, +0x18 -> +0x20; 7 instruction(s)' in n for l in notes for n in l):
    fails.append('1: expected two locals to move, got %r' % notes)
homeslot._saves = lambda records, frame: None
expect('2', 'DIFF')
homeslot._saves = saves
for what, changes in {
        'rbx saved in the first slot': {info + 14: 0x34, info + 15: 0x34},
        'rbx not pushed': {info + 15: 0x10},
        'version 2': {info: 2},
        'a code that is not known': {info + 13: 0x06},
        'a chained parent': {info: 0x21}}.items():
    expect('3 (%s)' % what, 'DIFF', changes)
for at in moved:
    expect('4 (the access at +%#x)' % at, 'DIFF', {F + at: 0x58 if code[at] == 0x50 else 0x60})
expect('4 (another register)', 'DIFF', {F + STORE + 2: 0x7C})
if os.path.exists(SRC[:-4] + '.obj'):
    os.remove(SRC[:-4] + '.obj')
if fails:
    print('\n'.join(fails))
    sys.exit(1)
print('ok: two locals in other home slots are accepted next to five pushes; every changed case fails')
