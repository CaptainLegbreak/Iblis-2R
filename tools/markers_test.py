#!/usr/bin/env python3
"""Checks for two lane-1 guards (run after changing either):

1. common.markers() ties a trailing address marker to its declaration when the parameters run over several lines
   (the unused-argument pass needs the callee's marker; 0x1403AE2C0 calling 0x1403ACFE0 lost it), and reports a
   marker it cannot tie, such as a stray `int nC);   // 0x...` after a finished statement, in MARKER_WARNINGS.
2. tools/submit.py refuses a result whose build is "ltcg" (match.py's link-time fallback, not accepted) and still
   takes a plain unit result.
"""
import json, os, shutil, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from common import *

fails = []
defs, refs = markers(os.path.join(HERE, 'marker_tests', 'multiline.cpp'))
want = {'sub_0000000140000010': 0x140000010, 'sub_0000000140000020': 0x140000020, 'sub_0000000140000030': 0x140000030}
for k, v in want.items():
    if refs.get(k) != v:
        fails.append('1: %s not tied to %#x (got %r)' % (k, v, refs.get(k)))
if 0x140000040 in refs.values():
    fails.append('1: the stray marker 0x140000040 was tied to a declaration')
if not any('0x0000000140000040' in w for w in MARKER_WARNINGS) or len(MARKER_WARNINGS) != 1:
    fails.append('1: expected one warning, for the stray marker: %r' % MARKER_WARNINGS)

sys.argv = ['submit.py', '0x0', '--chat', '2r-test']   # submit.py parses its arguments when its definitions load
src = open(os.path.join(HERE, 'submit.py')).read()
ns = {'__file__': os.path.join(HERE, 'submit.py')}
exec(compile(src[:src.index('vas = list(dict.fromkeys')], 'submit.py', 'exec'), ns)
va = '0x00000001DEADBEEF'
wd = os.path.join(WORK, short(va))
os.makedirs(wd, exist_ok=True)
try:
    cand = os.path.join(wd, 'candidate.cpp')
    open(cand, 'w').write('// submit guard test\n')
    for build, ok in (('unit', True), ('ltcg', False)):
        json.dump(dict(status='EQUAL', build=build, source_sha256=sha256(cand)), open(os.path.join(wd, 'last_compare.json'), 'w'))
        last, why = ns['check'](va, {va: ('claimed', dict(contributor=settings()['name'], chat='2r-test'))})
        if bool(last) != ok:
            fails.append('2: a %s result was %s: %s' % (build, 'refused' if ok else 'accepted', why))
finally:
    shutil.rmtree(wd)

if fails:
    print('\n'.join('FAIL ' + f for f in fails))
    sys.exit(1)
print('ok: multi-line markers tied, stray marker reported, ltcg result refused, unit result accepted')
