#!/usr/bin/env python3
"""Checks the home-slot pass on a real function that restores its registers through r11 (joint() in tools/homeslot.py).

  homeslot_r11test.py

0x1409B0960 has a large frame and ends `lea r11,[rsp+0x1a0]; mov rbx,[r11+0x18]; mov rdi,[r11+0x20]; mov rsp,r11`. Its rbx and rdi
sit in the second and third home slot; a unit uses the third and fourth.
1. The right source: EQUAL, by moving the two saves.
2. Must fail, with the original's code changed: one restore in another slot, the two swapped, another register restored,
   another register in the lea, another distance in the lea, no `mov rsp,r11`, one save in another slot, both saves in one slot.
3. Must fail: a jump that lands between the lea and the restores.
"""
import os, struct, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from common import *
import homeslot
import match

VA = 0x1409B0960
SRC = os.path.join(HERE, 'homeslot_tests', 'r11_%X.cpp' % VA)
img = Image(settings()['image'])
plain_read, patch, fails = img.read, {}, []


def read(rva, n):
    b = bytearray(plain_read(rva, n))
    for at, v in patch.items():
        if rva <= at < rva + n:
            b[at - rva] = v
    return bytes(b)


img.read = read


def expect(name, status, changes=None):
    patch.clear()
    for at, bs in (changes or {}).items():
        for i, x in enumerate(bytes.fromhex(bs)):
            patch[VA - BASE + at + i] = x
    r = match.run(va_key(VA), SRC, img, log=False)
    got = 'EQUAL' if r['status'] == 'INCONSISTENT' else r['status']
    if got != status:
        fails.append('%s: %s %s' % (name, got, ' '.join(r['problems'])[:300]))


code = plain_read(VA - BASE, 442)
assert code[0x1A5:0x1B8].hex() == '4c8d9c24a0010000498b5b18498b7b20498be3' and code[:10].hex() == '48895c241048897c2418', \
    'the original is not what this test was written for'
expect('the right source', 'EQUAL')
expect('rbx restored from the fourth slot', 'DIFF', {0x1B0: '28'})
expect('the two restores swapped', 'DIFF', {0x1B0: '20', 0x1B4: '18'})
expect('rsi restored instead of rbx', 'DIFF', {0x1AF: '73'})
expect('lea r10 instead of r11', 'DIFF', {0x1A7: '94'})
expect('another distance in the lea', 'DIFF', {0x1A9: 'a8'})
expect('no mov rsp,r11', 'DIFF', {0x1B5: '909090'})
expect('rbx saved in the first slot only', 'DIFF', {0x4: '08'})
expect('both saved in one slot', 'DIFF', {0x9: '10'})
expect('a jump to the restores', 'DIFF', {0x37: '%02x' % 0x7f, 0x39: '00'})
# a jump into the epilogue on both sides: the pass itself, on made-up code
md = homeslot._md()
ep = bytes.fromhex('4883ec20' '4c8d5c2420' '498b5b18' '498be3' 'c3')
if homeslot._accesses(list(md.disasm(ep, 0)))[0][2] != (0x18, 8, 'read'):
    fails.append('the made-up epilogue is not seen')
jump = list(md.disasm(ep + bytes.fromhex('ebf6'), 0))   # jmp to the restore
assert jump[-1].operands[0].imm == 9
try:
    homeslot._accesses(jump)
    fails.append('a jump into the epilogue is accepted')
except homeslot.Refused:
    pass
print('\n'.join('FAIL ' + f for f in fails) or 'ok: restores through r11 are accepted; every changed case fails')
sys.exit(bool(fails))
