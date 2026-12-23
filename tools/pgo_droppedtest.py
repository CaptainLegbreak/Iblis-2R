#!/usr/bin/env python3
"""Checks for a function that needs both the dropped-argument pass (tools/ltcg.py) and the guard layouts (tools/pgo.py).

  pgo_droppedtest.py

0x140185AE0 builds a small table behind the guard of a function-local static and calls 0x140188EF0 twice there, whose
first argument it never reads.
1. The right source is EQUAL and the result holds the changes of both passes; nothing is left unreviewed.
2. Must fail, each a small mistake in the source: another name, another value, the entries swapped, another flag, the
   guard tested the other way round, one entry less.
3. Must fail: the right source without the dropped argument in the table, without the guard layouts, and without the
   setups removed first; a refused result lists no changes.
4. With the argument in the table but not reviewed, the result says so, which submit.py refuses.
"""
import os, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from common import *
import ltcg, match, pgo

VA, CALLEE = '0x140185AE0', 0x140188EF0
BASE = open(os.path.join(HERE, 'ltcg_tests', 'guard_140185AE0.cpp')).read()
fails, img = [], Image(settings()['image'])
real_table, real_reviewed, real_strip, real_layouts = ltcg.table, ltcg.reviewed, ltcg.strip, match.pgo_layouts


def tables(listed, reviewed):
    """The dropped-argument table with argument 0 of the callee in it or not, whatever the file says today."""
    def table(partial=False):
        t = {k: v for k, v in real_table(partial).items() if k != CALLEE}
        return t if not listed else {**t, CALLEE: {'name': '', 'dropped': [0]}}

    def rev():
        r = {k: v for k, v in real_reviewed().items() if k != CALLEE}
        return {**r, CALLEE: {0}} if reviewed else r
    ltcg.table, ltcg.reviewed = table, rev


def run(text):
    with tempfile.TemporaryDirectory() as d:
        p = os.path.join(d, 'candidate.cpp')
        open(p, 'w').write(text)
        return match.run_build(VA, p, img, False, 'unit')


tables(True, True)
r = run(BASE)
if r['status'] != 'EQUAL' or [(x['callee'], x['argument']) for x in r['ltcg']] != [(va_key(CALLEE), 1)] * 2 or not r['pgo'] or r['ltcg_unreviewed'] \
        or not any(n.startswith('  LTCG: removed 2') for n in r['compared']) or not any(n.startswith('  PGO: ') for n in r['compared']):
    fails.append('1: %s ltcg %s pgo %s %s' % (r['status'], r['ltcg'], r['pgo'], r['problems'][:2]))
for what, a, b in (('another name', '{ "hide", 1 }', '{ "hid!", 1 }'), ('another value', '{ "hide", 1 }', '{ "hide", 2 }'),
                   ('the entries swapped', '{ "show", 0 },\n                { "hide", 1 },', '{ "hide", 1 },\n                { "show", 0 },'),
                   ('another flag', 'g_0000000141F8B4B8 == -1', 'g_0000000141F8B4B8 == 0'),
                   ('the guard the other way round', 'g_0000000141F8B4B8 > _Init_thread_epoch', 'g_0000000141F8B4B8 < _Init_thread_epoch'),
                   ('an entry less', '                { "hide", 1 },\n', '')):
    assert BASE.count(a) == 1, (what, BASE.count(a))
    r = run(BASE.replace(a, b))
    if r['status'] != 'DIFF' or r['ltcg'] or r['pgo']:
        fails.append('2: %s with %s' % (r['status'], what))
tables(False, False)
r = run(BASE)
if r['status'] != 'DIFF':
    fails.append('3: %s without the argument in the table' % r['status'])
tables(True, True)
match.pgo_layouts = lambda *a: None
r = run(BASE)
match.pgo_layouts = real_layouts
if r['status'] != 'DIFF' or r['ltcg'] or r['pgo']:
    fails.append('3: %s without the guard layouts' % r['status'])
ltcg.strip = lambda *a, **k: (None, [])
r = run(BASE)
ltcg.strip = real_strip
if r['status'] != 'DIFF' or r['ltcg'] or r['pgo']:
    fails.append('3: %s without the setups removed' % r['status'])
tables(True, False)
r = run(BASE)
if r['status'] != 'EQUAL' or not r['ltcg_unreviewed']:
    fails.append('4: %s, unreviewed: %s' % (r['status'], r['ltcg_unreviewed']))
if fails:
    print('\n'.join('FAIL ' + f for f in fails))
    sys.exit(1)
print('ok: both passes together match the right source only, and the result lists what each of them changed')
