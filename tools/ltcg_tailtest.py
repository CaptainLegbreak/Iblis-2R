#!/usr/bin/env python3
"""Checks for the dropped-argument pass on tail calls (tools/ltcg.py strip()). Run after any change to that pass.

  ltcg_tailtest.py

1. 0x14007A650 tail-calls 0x140155510, whose second argument the reviewed table drops: EQUAL, with the
   `xor edx, edx` before the jmp removed and labelled "tail call".
2. Must fail: the same function with a real third argument (`true`, set in r8 before the jmp). The table does not drop
   it, so the pass keeps its setup and the compare fails.
3. Must fail: on that object, with a table that (as proved-args or the partial pass might) also drops the third
   argument, strip() still removes only the reviewed second argument at the tail call: tail calls take the reviewed
   table alone.
4. A jmp inside the function is never treated as a tail call (strip() only looks at jmps whose relocation leaves the
   function); checked by the records of 1 and 3 naming only the callee.
"""
import os, re, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from common import *
import ltcg

VA = '0x14007A650'
CALLEE = 0x140155510
T = os.path.join(HERE, 'ltcg_tests')


def match(src):
    r = subprocess.run([sys.executable, os.path.join(HERE, 'match.py'), VA, '--src', src, '--scratch'],
                       capture_output=True, text=True)
    return r.stdout + r.stderr


fails = []
out = match(os.path.join(T, 'tail_14007A650.cpp'))
if not re.search(r'^EQUAL', out, re.M) or 'tail call' not in out or 'xor edx, edx' not in out:
    fails.append('1: expected EQUAL with the tail call setup removed:\n' + out)
out2 = match(os.path.join(T, 'tail_14007A650_realarg.cpp'))
if re.search(r'^EQUAL', out2, re.M):
    fails.append('2: a real third argument before the tail call matched:\n' + out2)
if re.search(r'r8', ''.join(l for l in out2.splitlines() if 'LTCG: removed' in l)):
    fails.append('2: the third argument\'s setup was removed:\n' + out2)

# 3: strip() directly, with a table that also drops the third argument
import match as M
src = os.path.join(T, 'tail_14007A650_realarg.cpp')
obj = Obj(os.path.join(T, 'tail_14007A650_realarg.obj'))
defs, refs = markers(src)
c = M.Comparer(Image(settings()['image']), obj, defs, refs)
fsym = [s for s in obj.symbols.values() if s['type'] == 0x20 and 'sub_000000014007A650' in s['name'] and s['sec']][0]
drops = dict(ltcg.table())
drops[CALLEE] = dict(drops.get(CALLEE, {}), dropped=[1, 2])
_, recs = ltcg.strip(obj, fsym, c.marker_for, drops)
if [r['argument'] for r in recs] != [2] or not all(r.get('tail') for r in recs) or \
        any(r['callee'] != va_key(CALLEE) for r in recs):
    fails.append('3: expected only argument 2 removed at the tail call, got %r' % recs)

for f in ('tail_14007A650.obj', 'tail_14007A650_realarg.obj'):
    if os.path.exists(os.path.join(T, f)):
        os.remove(os.path.join(T, f))
if fails:
    print('\n'.join('FAIL ' + f for f in fails))
    sys.exit(1)
print('ok: tail-call checks passed (1 EQUAL, 2 and 3 fail as they must)')
