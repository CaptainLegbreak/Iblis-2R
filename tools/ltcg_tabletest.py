#!/usr/bin/env python3
"""Checks for the dropped-argument pass on a function with jump tables (tools/ltcg.py strip()). Run after any change to that pass.

0x1412F9680 (PCRE's compile_simple_assertion_matchingpath) has a jump table and a byte table behind its code, whose bytes don't decode as
instructions, and calls 0x1412EC570 twice, whose fourth argument the reviewed table drops.
1. EQUAL with a constant passed there, and exactly those two setups removed.
2. Must fail: the same source with one other constant in it.
3. Must fail: the entries of the jump table are compared, not skipped. One is made to point at another case.
4. The tables are never read as code: no instruction strip() looks at lies in them, and their bytes and relocations come out as
   they went in, moved with the code.
"""
import os, shutil, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from common import *
import ltcg, match

VA = '0x00000001412F9680'
img, tmp, fails = Image(settings()['image']), tempfile.mkdtemp(prefix='iblis-table-test-'), []
source = open(os.path.join(HERE, 'ltcg_tests', 'table_1412F9680.cpp')).read()
call = 'sub_00000001412EC570(compiler, (op), (dst), (dstw), (type))'
assert source.count(call) == 1
source = source.replace(call, call.replace('(dstw)', '0x100'))


def run(text, name='t.cpp'):
    p = os.path.join(tmp, name)
    open(p, 'w').write(text)
    return p, match.run(VA, p, img, log=False)


try:
    p, r = run(source)
    if r['status'] != 'EQUAL' or [(x['callee'], x['argument'], x['removed']) for x in r['ltcg']] != [('0x00000001412EC570', 4, 'mov r9d, 0x100')] * 2:
        fails.append('1: %s %s %s' % (r['status'], r.get('ltcg'), r['problems'][:2]))
    obj, (defs, refs) = Obj(p[:-4] + '.obj'), markers(p)

    other = source.replace('0x100, (type)', '0x100, (type) + 1')
    _, r = run(other, 'other.cpp')
    if r['status'] != 'DIFF':
        fails.append('2: %s' % r['status'])

    f = [s for s in obj.functions() if undecorate_base(s['name']) == 'compile_simple_assertion_matchingpath'][0]
    sec = obj.sections[f['sec'] - 1]
    in_table = [k for k, (off, i, kind) in enumerate(sec['relocs']) if kind == 'ADDR32NB' and obj.symbols[i]['value'] < off]
    labels = [obj.symbols[sec['relocs'][k][1]]['value'] for k in in_table]
    c = match.Comparer(img, obj, defs, refs)
    out, recs = ltcg.strip(obj, f, c.marker_for, ltcg.table())
    if out is None or len(recs) != 2:
        fails.append('4: %d setups removed' % len(recs))
    else:
        new = out.sections[f['sec'] - 1]
        at, to = min(sec['relocs'][k][0] for k in in_table), min(new['relocs'][k][0] for k in range(len(new['relocs']))
                                                                  if new['relocs'][k][2] == 'ADDR32NB' and out.symbols[new['relocs'][k][1]]['value'] < new['relocs'][k][0])
        if sec['data'][at:] != new['data'][to:] or not at > to or to % 4:
            fails.append('4: the tables changed (%#x to %#x)' % (at, to))
        moved = [out.symbols[i]['value'] for off, i, kind in new['relocs'] if off >= to]
        if len(moved) != len(labels) or any(sec['data'][a:a + 2] != new['data'][b:b + 2] for a, b in zip(labels, moved)):
            fails.append('4: an entry points at other code than before')

        # 3: the same object with one entry pointing at another case
        k = next(k for k in range(1, len(in_table)) if labels[k] != labels[0])
        rel = list(sec['relocs'])
        rel[in_table[0]] = (rel[in_table[0]][0], rel[in_table[k]][1], rel[in_table[0]][2])
        sec['relocs'] = rel
        bad, _ = ltcg.strip(obj, f, c.marker_for, ltcg.table())
        try:
            match.Comparer(img, bad, defs, refs).reference(bad.symbols[f['idx']], int(VA, 16), 0, 'target')
            fails.append('3: a table with a wrong entry was accepted')
        except match.Mismatch:
            pass
finally:
    shutil.rmtree(tmp, ignore_errors=True)
if fails:
    print('\n'.join('FAIL ' + f for f in fails))
    sys.exit(1)
print('ok: dropped setups are removed from a function with jump tables, and the tables stay what they are')
