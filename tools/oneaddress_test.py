#!/usr/bin/env python3
"""Checks that a variable the unit defines sits at one address (Comparer.place and torn in tools/match.py). Run after any
change to them.

1. 0x140079D20 and 0x1407CCEB0 with the right sources are EQUAL.
2. Must fail, each with bytes that are equal everywhere: in 0x140079D20 the member only the destructor touches at other
   offsets (as it was recorded, 0x10 too low, and 8 too high), in 0x1407CCEB0 the last use of the settings one byte off.
   The message names the variable and both addresses.
3. The same wrong sources are EQUAL without the check, so nothing else notices them.
4. By hand: what is one variable and what isn't. Two references that agree, two variables, one function at two addresses
   (told apart elsewhere) and different bytes of an anonymous section pass; one byte of such a section at two addresses doesn't.
"""
import os, sys, tempfile, shutil
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from common import *
import match

tmp, fails, img = tempfile.mkdtemp(prefix='iblis-oneaddress-test-'), [], Image(settings()['image'])
text = {va: open(os.path.join(HERE, 'match_tests', 'oneaddress_%s.cpp' % va)).read() for va in ('140079D20', '1407CCEB0')}
GAP, LAST = '    char _unk0xE40[0x10];                   // 0xE40\n', '+ 0x10'


def run(va, source):
    p = os.path.join(tmp, 'candidate.cpp')
    open(p, 'w').write(source)
    return match.run_build(va_key(va), p, img, False, 'unit')


def last(source, new):
    at = source.rindex(LAST)
    return source[:at] + new + source[at + len(LAST):]


try:
    for va, source in text.items():
        r = run(va, source)
        if r['status'] != 'EQUAL':
            fails.append('1: 0x%s: %s %s' % (va, r['status'], r['problems'][:1]))
    assert GAP in text['140079D20']
    WRONG = {
        'the member as recorded': ('140079D20', text['140079D20'].replace(GAP, ''), 0x10, '0x141f892a0'),
        'the member after a longer gap': ('140079D20', text['140079D20'].replace('_unk0xE40[0x10]', '_unk0xE40[0x20]'), 0x10, '0x141f892a0'),
        'the settings a byte off': ('1407CCEB0', last(text['1407CCEB0'], '+ 0x11'), 1, '0x1420684b0'),
    }
    torn = match.Comparer.torn
    for what, (va, source, off, right) in WRONG.items():
        r = run(va, source)
        said = r['problems'][0] if r['problems'] else ''
        if r['status'] != 'DIFF' or 'would start at' not in said or right not in said or '%#x bytes off' % off not in said:
            fails.append('2: %s: %s %s' % (what, r['status'], said[:300]))
        match.Comparer.torn = lambda self: []
        r = run(va, source)
        match.Comparer.torn = torn
        if r['status'] != 'EQUAL':
            fails.append('3: %s is %s without the check: this case shows nothing' % (what, r['status']))

    class Unit:
        sections = [{'name': '.text$mn'}, {'name': '.bss'}, {'name': '.rdata'}]
        symbols = {i: dict(idx=i, name=n, type=t, sec=s, value=v, cls=3) for i, (n, t, s, v) in enumerate([
            ('?f@@YAXXZ', 0x20, 1, 0), ('?a@@3HA', 0, 2, 0x10), ('?b@@3HA', 0, 2, 0x20), ('.rdata', 0, 3, 0), ('$LN3', 0, 1, 0x30)])}

    def one(*refs):
        c = match.Comparer(img, Unit(), {}, {})
        for idx, S, addend in refs:
            c.place(Unit.symbols[idx], S, addend, 'f+%#x' % S)
        return c.torn()
    A, B = 0x141E00000, 0x141E00010
    for what, want, refs in (
            ('one variable, one address', 0, [(1, A, 0), (1, A, 8), (1, A, 0)]),
            ('one variable, two addresses', 1, [(1, A, 0), (1, B, 0)]),
            ('two addresses from two offsets', 1, [(1, A, 0), (1, B, 0x10)]),
            ('two variables', 0, [(1, A, 0), (2, B, 0)]),
            ('two torn variables', 2, [(1, A, 0), (1, B, 0), (2, B, 0), (2, B + 0x10, 0)]),
            ('one function, two addresses', 0, [(0, A, 0), (0, B, 0)]),
            ('a label in the code', 0, [(4, A, 0), (4, B, 0)]),
            ('two bytes of a section', 0, [(3, A, 0), (3, B, 0x40)]),
            ('one byte of a section, two addresses', 1, [(3, A, 8), (3, B, 8)])):
        got = one(*refs)
        if len(got) != want:
            fails.append('4: %s: %s' % (what, got))
finally:
    shutil.rmtree(tmp, ignore_errors=True)
if fails:
    print('\n'.join('FAIL ' + f for f in fails))
    sys.exit(1)
print('ok: a variable of the unit has one address, and equal bytes no longer hide a second one')
