#!/usr/bin/env python3
"""Checks the home-slot pass on functions with no stack frame (tools/homeslot.py _frameless()).

  homeslot_framelesstest.py

0x140EC51D0 saves rbx in the third home slot where a unit picks the first, and never moves rsp.
1. The right source: EQUAL, by moving that one save and restore and their unwind code.
2. Must fail: the same with the frameless rule switched off.
3. Must fail, with the original changed: the restore reads another slot; the save is outside the home slots; another register
   is saved; any other byte differs; the unwind record's offset doesn't agree with the code, or the record has a push, an
   allocation, a frame register, a handler flag or a chained parent.
4. Must fail, with both sides changed alike: another instruction uses a slot that takes part.
5. Must fail, with our own unwind record holding an allocation.
6. Code that a function without a frame may and may not have, one instruction at a time.
"""
import copy, os, struct, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from common import *
import homeslot
import match

VA = 0x140EC51D0
SRC = os.path.join(HERE, 'homeslot_tests', 'frameless_%X.cpp' % VA)
img = Image(settings()['image'])
plain_read, frameless, normalise = img.read, homeslot._frameless, homeslot.normalise
patch, fails, notes = {}, [], []


def read(rva, n):
    b = bytearray(plain_read(rva, n))
    for at, v in patch.items():
        if rva <= at < rva + n:
            b[at - rva] = v
    return bytes(b)


img.read = read


def noted(obj, fsym, img, va, *more):
    out = normalise(obj, fsym, img, va, *more)
    notes.append(out[1])
    return out


homeslot.normalise = noted


def run():
    del notes[:]
    r = match.run(va_key(VA), SRC, img, log=False)
    # INCONSISTENT: the bytes are equal and only a name or prototype differs from the verified tree's, which may change
    return ('EQUAL' if r['status'] == 'INCONSISTENT' else r['status']), ' '.join(r['problems'])


def expect(name, status, changes=None):
    patch.clear()
    patch.update(changes or {})
    got, problems = run()
    if got != status:
        fails.append('%s: %s %s' % (name, got, problems[:300]))


F = VA - BASE
begin, end, info = img.unwind(F)
code = plain_read(F, end - begin)
SAVE, RESTORE = 0, code.rindex(b'\x48\x8b\x5c\x24\x18')
ARG = code.index(b'\x83\x7c\x24\x28')   # cmp dword [rsp+0x28], imm: the fifth argument
head = plain_read(info, 8)
assert code[:5] == b'\x48\x89\x5c\x24\x18' and head[2] == 2 and head[5] == 0x34, 'the original is not what this test was written for'

expect('1', 'EQUAL')
if not any('rbx home +0x8 -> +0x18; 2 instruction(s), 1 unwind code(s)' in n for l in notes for n in l):
    fails.append('1: expected one save, one restore and one unwind code to move, got %r' % notes)
homeslot._frameless = lambda *a: False
expect('2', 'DIFF')
homeslot._frameless = frameless
for what, changes in {
        'the restore from the second slot': {F + RESTORE + 4: 0x10},
        'save and restore above the home slots': {F + SAVE + 4: 0x30, F + RESTORE + 4: 0x30, info + 6: 6},
        'save and restore below them': {F + SAVE + 4: 0, F + RESTORE + 4: 0, info + 6: 0},
        'half a slot off': {F + SAVE + 4: 0x14, F + RESTORE + 4: 0x14},
        'another register saved': {F + SAVE + 2: 0x6c, F + RESTORE + 2: 0x6c, info + 5: 0x54},
        'another byte': {F + 5: code[5] ^ 1},
        'an unwind offset that disagrees': {info + 6: 1},
        'a push code': {info + 5: 0x30},
        'an allocation code': {info + 5: 0x32},
        'a large allocation code': {info + 5: 0x01},
        'a frame register': {info + 3: 5},
        'an exception handler': {info: 0x09},
        'a chained parent': {info: 0x21}}.items():
    expect('3 (%s)' % what, 'DIFF', changes)


def edited(where):
    """match.py with our object's bytes changed too, just before the pass sees it."""
    def go(obj, fsym, img, va, *more):
        o = copy.copy(obj)
        o.sections = [dict(s) for s in obj.sections]
        where(o, fsym)
        return noted(o, fsym, img, va, *more)
    homeslot.normalise = go


def put(o, sec, at, v):
    d = bytearray(o.sections[sec]['data'])
    d[at] = v
    o.sections[sec]['data'] = bytes(d)


for slot in (0x08, 0x18):
    edited(lambda o, f: put(o, f['sec'] - 1, f['value'] + ARG + 3, slot))
    expect('4 (slot +%#x used twice)' % slot, 'DIFF', {F + ARG + 3: slot})
    if not any('uses a paired home slot' in n for l in notes for n in l):
        fails.append('4: refused for another reason: %r' % notes)


def allocation(o, f):
    for i, s in enumerate(o.sections):
        if s['name'] == '.xdata' and s['data'][2] == 2 and s['data'][5] == 0x34:
            put(o, i, 5, 0x32)


edited(allocation)
expect('5', 'DIFF')
if not any('no fixed frame' in n for l in notes for n in l):
    fails.append('5: refused for another reason: %r' % notes)

md = homeslot._md()
for text, ok in {
        '48895c2408 c3': True,           # mov [rsp+8], rbx
        '8b44240c c3': True,             # mov eax, [rsp+0xc]
        '0f10442428 c3': True,           # movups xmm0, [rsp+0x28]
        '0f11442408 c3': True,           # movups [rsp+8], xmm0: two slots, which the slot checks count
        'eb00 c3': True,                 # jmp
        '53 5b c3': False,               # push rbx, pop rbx
        '4883ec28 4883c428 c3': False,   # sub rsp, add rsp
        '488d442408 c3': False,          # lea rax, [rsp+8]
        '488bc4 c3': False,              # mov rax, rsp
        '488be0 c3': False,              # mov rsp, rax
        'e800000000 c3': False,          # call
        'ff542408 c3': False,            # call [rsp+8]
        '488b440408 c3': False,          # mov rax, [rsp+rax+8]
        '488b0424 c3': False,            # mov rax, [rsp]: the return address
        '48895c24f8 c3': False,          # mov [rsp-8], rbx
        '4889642408 c3': False,          # mov [rsp+8], rsp
        '9c 9d c3': False,               # pushfq, popfq
        'c9 c3': False,                  # leave
        'c21000': False}.items():        # ret 0x10
    insns = list(md.disasm(bytes.fromhex(text.replace(' ', '')), 0))
    if homeslot._still(insns) != ok:
        fails.append('6: %s: expected %s' % ('; '.join('%s %s' % (i.mnemonic, i.op_str) for i in insns), ok))
if os.path.exists(SRC[:-4] + '.obj'):
    os.remove(SRC[:-4] + '.obj')
if fails:
    print('\n'.join(fails))
    sys.exit(1)
print('ok: a save in another home slot of a function without a frame is accepted; every changed case fails')
