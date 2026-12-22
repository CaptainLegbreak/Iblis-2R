#!/usr/bin/env python3
"""Checks that the dropped-argument pass moves the unwind codes with the code (tools/ltcg.py _move_unwind_codes()).

  ltcg_unwindtest.py

0x1405E89F0 saves two registers late, after a setup of an argument 0x1405EABA0 never reads. (The test takes that argument
as reviewed by itself, whatever the table says.)
1. With the setup taken out, the code and the whole unwind record equal the original's: EQUAL.
2. Must fail: the codes left where they were.
3. Must fail: each byte that was moved, one off.
4. Must fail: the setup kept.
"""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from common import *
import ltcg
import match

VA, CALLEE = 0x1405E89F0, 0x1405EABA0
SRC = os.path.join(HERE, 'ltcg_tests', 'unwind_%X.cpp' % VA)
img = Image(settings()['image'])
table, reviewed, move = ltcg.table, ltcg.reviewed, ltcg._move_unwind_codes
drop = {0}
ltcg.reviewed = lambda: {**reviewed(), CALLEE: set(drop)}


def patched(partial=False):
    t = dict(table(partial))
    t[CALLEE] = dict(t.get(CALLEE, {}), dropped=sorted(drop))
    return t


ltcg.table = patched
fails, moved = [], []


def run():
    r = match.run(va_key(VA), SRC, img, log=False)
    # INCONSISTENT: the bytes are equal and only a name or prototype differs from the verified tree's, which may change
    return 'EQUAL' if r['status'] == 'INCONSISTENT' else r['status'], ' '.join(r['problems'])


def expect(name, status, text=''):
    got, problems = run()
    if got != status or text not in problems:
        fails.append('%s: %s %s' % (name, got, problems[:300]))


def noted(obj, o2, fsym, end, new):
    move(obj, o2, fsym, end, new)
    del moved[:]
    for i, (a, b) in enumerate(zip(obj.sections, o2.sections)):
        if a['name'] == '.xdata':
            moved.extend((i, k) for k in range(len(a['data'])) if a['data'][k] != b['data'][k])


ltcg._move_unwind_codes = noted
expect('1', 'EQUAL')
if len(moved) != 3:
    fails.append('1: expected the prologue size and two late saves to move, got %r' % moved)
places = list(moved)
ltcg._move_unwind_codes = lambda *a: None
expect('2', 'DIFF', 'unwind info of')
for i, k in places:
    for step in (-1, 1):
        def off(obj, o2, fsym, end, new):
            move(obj, o2, fsym, end, new)
            d = bytearray(o2.sections[i]['data'])
            d[k] += step
            o2.sections[i]['data'] = bytes(d)
        ltcg._move_unwind_codes = off
        expect('3 (byte %d, %+d)' % (k, step), 'DIFF', 'unwind info of')
ltcg._move_unwind_codes = move
drop.clear()
expect('4', 'DIFF')
if os.path.exists(SRC[:-4] + '.obj'):
    os.remove(SRC[:-4] + '.obj')
if fails:
    print('\n'.join(fails))
    sys.exit(1)
print('ok: equal with %d unwind bytes moved; not moved, or any of them one off, fails' % len(places))
