#!/usr/bin/env python3
"""Checks the home-slot pass (tools/homeslot.py) on made-up functions, by running what it accepts.

  homeslot_slottest.py [COUNT [SEED]]     (default 20000 pairs, seed 1)

Each pair is a small function that saves registers, reads and writes whole home slots and parts of them (1 to 16 bytes), and
a changed copy that stands for the original: slots swapped, some of them only in places, or an access moved. Where the pass
calls the two equal, both are run byte by byte with every register, the arguments on the stack and each untouched home slot
as unknowns, and must leave the same registers and the same bytes outside the home slots.
1. No pair that does something else is accepted, and enough pairs that do the same are.
2. Must be refused: a 4-byte access to the upper half of a slot that a saved register moves into or out of, a 16-byte access
   that reaches into one, and a local whose second slot would have to go somewhere else.
"""
import collections, os, random, struct, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from common import *
import homeslot

SAVED = (3, 5, 6, 7)   # rbx, rbp, rsi, rdi
FREE = (0, 1, 2, 8, 9)
HOMES = (8, 16, 24, 32)
RVA, INFO = 0x1000, 0x2000


def encode(op, frame):
    """The bytes of one instruction. Slots are given as bytes above the return address."""
    kind, reg, at, size = op
    if kind == 'xor':   # xor reg, at
        return bytes([0x48 | (4 if reg > 7 else 0) | (1 if at > 7 else 0), 0x33, 0xC0 | (reg & 7) << 3 | at & 7])
    store, tail = kind == 'store', bytes([0x44 | (reg & 7) << 3, 0x24, at + frame])
    if size == 16:      # movups, xmm register `reg`
        return (b'\x44' if reg > 7 else b'') + bytes([0x0F, 0x11 if store else 0x10]) + tail
    rex = bytes([0x40 | (8 if size == 8 else 0) | (4 if reg > 7 else 0)])
    if size >= 4:
        return rex + bytes([0x89 if store else 0x8B]) + tail
    if store:
        return (b'\x66' if size == 2 else b'') + rex + bytes([0x89 if size == 2 else 0x88]) + tail
    return rex + bytes([0x0F, 0xB7 if size == 2 else 0xB6]) + tail   # movzx r32


def build(ops, frame):
    """(code, unwind record): the saves come first, then `sub rsp`, the body, the restores, `add rsp` and `ret`."""
    code, codes = b'', []
    saves = [o for o in ops if o[0] == 'save']
    for o in saves:
        code += encode(('store',) + o[1:], 0)
        codes.append((len(code), o[1], o[2]))
    if frame:
        code += bytes([0x48, 0x83, 0xEC, frame])
        codes.append((len(code), None, 0))
    prologue = len(code)
    for o in ops:
        if o[0] in ('store', 'load', 'xor'):
            code += encode(o, frame)
    for o in ops:
        if o[0] == 'restore':
            code += encode(('load',) + o[1:], frame)
    if frame:
        code += bytes([0x48, 0x83, 0xC4, frame])
    info = b''
    for off, reg, at in reversed(codes):
        info += bytes([off, 2 | (frame // 8 - 1) << 4]) if reg is None else bytes([off, 4 | reg << 4]) + struct.pack('<H', (at + frame) // 8)
    return code + b'\xC3', bytes([1, prologue if codes else 0, len(info) // 2, 0]) + info


def run(ops, names):
    """What the function leaves behind: its registers and the bytes from the fifth argument up. `names` gives an untouched
    home slot the number of the slot it stands for on our side."""
    regs = {(k, r): [(k, r, i) for i in range(16)] for k in 'rx' for r in range(16)}
    mem, count = {}, 0

    def byte(a):
        return mem[a] if a in mem else ('stack', names.get(a // 8, a // 8) if a < 40 else a // 8, a % 8)
    for kind, reg, at, size in ops:
        name = ('x' if size == 16 else 'r', reg)
        if kind in ('store', 'save'):
            mem.update({at + i: regs[name][i] for i in range(size)})
        elif kind in ('load', 'restore'):
            regs[name] = [byte(at + i) if i < size else 0 for i in range(16)]
        else:
            count += 1
            regs[name] = [('xor', count, i, tuple(regs[name][:8]), tuple(regs['r', at][:8])) for i in range(16)]
    return {k: tuple(v[:16 if k[0] == 'x' else 8]) for k, v in regs.items()}, {a: v for a, v in mem.items() if a >= 40}


class Unit:
    def __init__(self, code, info):
        self.sections = [
            {'name': '.text$mn', 'data': code, 'relocs': []},
            {'name': '.xdata', 'data': info, 'relocs': []},
            {'name': '.pdata', 'data': struct.pack('<iii', 0, len(code), 0), 'relocs': [(0, 0, 'ADDR32NB'), (4, 0, 'ADDR32NB'), (8, 1, 'ADDR32NB')]}]
        self.symbols = {0: {'name': 'f', 'sec': 1, 'value': 0, 'type': 0x20}, 1: {'name': '$unwind$f', 'sec': 2, 'value': 0, 'type': 0}}


class Original:
    def __init__(self, code, info):
        self.parts = {RVA: code, INFO: info}

    def read(self, rva, n):
        for at, data in self.parts.items():
            if at <= rva < at + 0x1000:
                return (data[rva - at:] + bytes(n))[:n]
        raise ValueError(rva)

    def unwind_chain(self, rva):
        return [(RVA, RVA + len(self.parts[RVA]), INFO)]


def judge(ours, theirs, frame):
    """('same' | 'refused' | 'differs' | 'equal' | 'WRONG', why)"""
    (a, ia), (b, ib) = build(ours, frame), build(theirs, frame)
    if a == b:
        return 'same', ''
    unit = Unit(a, ia)
    new, notes = homeslot.normalise(unit, unit.symbols[0], Original(b, ib), RVA + BASE)
    if new is None:
        return 'refused', notes[0]
    if new.sections[0]['data'] != b or new.sections[1]['data'] != ib:
        return 'differs', ''   # match.py compares again and says so
    names = {y[2] // 8 + i: x[2] // 8 + i for x, y in zip(ours, theirs) if x[0] != 'xor' for i in range(2 if x[3] == 16 else 1)}
    names = {k: v for k, v in names.items() if 1 <= k <= 4}
    return ('equal' if run(ours, {}) == run(theirs, names) else 'WRONG'), notes[0]


def random_access(rng, regs, slots):
    size = rng.choice((8, 8, 8, 4, 4, 2, 1, 16))
    at = rng.choice(slots) + (rng.randrange(0, 8, size) if size < 8 else 0)
    return rng.choice(('store', 'load')), rng.choice(FREE) if size == 16 else rng.choice(regs), at, size


def random_pair(rng):
    saved = rng.sample(SAVED, rng.choice((0, 1, 1, 2)))
    homes = rng.sample(HOMES, len(saved))
    regs, body = FREE + tuple(saved), []
    for _ in range(rng.randint(1, 5)):
        if rng.random() < .25:
            body.append(('xor', rng.choice(regs), rng.choice(regs), 8))
        else:
            body.append(random_access(rng, regs, HOMES + (40,)))
    ours = [('save', r, h, 8) for r, h in zip(saved, homes)] + body + [('restore', r, h, 8) for r, h in zip(saved, homes)]
    to = dict(zip(HOMES, rng.sample(HOMES, 4)))
    if rng.random() < .5:
        x, y = rng.sample(HOMES, 2)
        to = {h: y if h == x else x if h == y else h for h in HOMES}
    partly, moved = rng.random() < .3, rng.random() < .15
    theirs = []
    for kind, reg, at, size in ours:
        if kind != 'xor':
            if at < 40 and not (partly and rng.random() < .4):
                at = to[at // 8 * 8] + at % 8
            if moved and rng.random() < .3:
                at = rng.choice(HOMES + (40,)) + at % 8
        theirs.append((kind, reg, at, size))
    return ours, theirs


def main():
    count, seed = int(sys.argv[1]) if len(sys.argv) > 1 else 20000, int(sys.argv[2]) if len(sys.argv) > 2 else 1
    rng, seen, fails = random.Random(seed), collections.Counter(), []
    for _ in range(count):
        ours, theirs = random_pair(rng)
        frame = rng.choice(FRAMES)
        got, why = judge(ours, theirs, frame)
        seen[got] += 1
        if got == 'WRONG' and len(fails) < 5:
            fails.append('1: accepted, but does something else (frame %#x, %s)\n   ours:   %s\n   theirs: %s' % (frame, why, ours, theirs))
    if not fails and seen['equal'] < count // 100:
        fails.append('1: only %d of %d pairs were accepted: the test shows too little' % (seen['equal'], count))

    S = lambda r, a: [('save', r, a, 8)]
    R = lambda r, a: [('restore', r, a, 8)]
    for what, a, b, body, body2 in (
            ('upper half of the slot a save moves into', 8, 16, [('store', 1, 20, 4), ('load', 0, 20, 4)], None),
            ('upper half of the slot a save moves out of', 8, 16, [('store', 1, 12, 4), ('load', 0, 12, 4)], None),
            ('last byte of a slot', 8, 24, [('store', 1, 31, 1), ('load', 0, 31, 1)], None),
            ('16 bytes that reach into the slot', 8, 24, [('store', 1, 16, 16), ('load', 0, 16, 16)], None)):
        for frame in FRAMES:
            got, why = judge(S(3, a) + body + R(3, a), S(3, b) + (body2 or body) + R(3, b), frame)
            if got != 'refused':
                fails.append('2: %s (frame %#x): %s %s' % (what, frame, got, why))
    for frame in FRAMES:
        # a 16-byte local over slots 1 and 2 read back in halves, the second half from another slot
        got, why = judge([('store', 1, 8, 16), ('load', 0, 16, 8)], [('store', 1, 16, 16), ('load', 0, 8, 8)], frame)
        if got != 'refused':
            fails.append('2: a local of two slots taken apart (frame %#x): %s %s' % (frame, got, why))
        got, why = judge([('store', 1, 8, 16), ('load', 0, 16, 8)], [('store', 1, 16, 16), ('load', 0, 24, 8)], frame)
        if got != 'equal':
            fails.append('2: a local of two slots moved whole (frame %#x): %s %s' % (frame, got, why))
        got, why = judge([('store', 1, 32, 16), ('load', 0, 32, 8)], [('store', 1, 8, 16), ('load', 0, 8, 8)], frame)
        if got != 'refused':
            fails.append('2: a local that reaches into the fifth argument (frame %#x): %s %s' % (frame, got, why))
    if fails:
        print('\n'.join(fails))
        sys.exit(1)
    print('ok: %d pairs, %s' % (count, ', '.join('%d %s' % (n, k) for k, n in seen.most_common())))


FRAMES = (0, 0x20, 0x40)

if __name__ == '__main__':
    main()
