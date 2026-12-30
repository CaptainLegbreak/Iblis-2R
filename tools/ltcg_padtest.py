#!/usr/bin/env python3
"""Checks for the padding before a function's jump tables (tools/ltcg.py strip()). Run after any change to that pass.

A jump table lies on a multiple of 4. Where the unit's code ends on one by itself there are no nops before the table; once a dropped
argument's setup is taken out, the code ends elsewhere and the image has nops there. strip() has to write them.
1. EQUAL: 0x140283E90, whose empty assertion text (`lea rdx, [""]`, 7 bytes) is dropped, 3 bytes of padding in the image, none in the unit.
2. Must fail: the same source with one other constant in it.
"""
import os, shutil, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from common import *
import match

VA = '0x0000000140283E90'
img, tmp, fails = Image(settings()['image']), tempfile.mkdtemp(prefix='iblis-pad-test-'), []
source = open(os.path.join(HERE, 'ltcg_tests', 'pad_140283E90.cpp')).read()


def run(text, name):
    p = os.path.join(tmp, name)
    open(p, 'w').write(text)
    return match.run(VA, p, img, log=False)


try:
    r = run(source, 't.cpp')
    if r['status'] != 'EQUAL' or len(r['ltcg']) != 1:
        fails.append('1: %s %s %s' % (r['status'], r.get('ltcg'), r['problems'][:2]))
    assert source.count('gap228[0x1378]') == 1
    r = run(source.replace('gap228[0x1378]', 'gap228[0x1380]'), 'other.cpp')
    if r['status'] != 'DIFF':
        fails.append('2: %s' % r['status'])
finally:
    shutil.rmtree(tmp, ignore_errors=True)
if fails:
    print('\n'.join('FAIL ' + f for f in fails))
    sys.exit(1)
print('ok: the padding before a jump table is written where the removals make it necessary')
