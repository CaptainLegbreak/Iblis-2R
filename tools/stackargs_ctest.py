#!/usr/bin/env python3
"""Checks for what the dropped stack argument pass (tools/stackargs.py) takes in C. Run after any change to it.

0x1413010C0 (PCRE) passes `stacksize - framesize` for the fifth argument of 0x1412EDC90, init_frame, a C function that never reads it.
The test puts that entry in the reviewed table for itself.
1. EQUAL, and the result says that the call was compiled without the argument.
2. Must fail: the same source with 1 added to init_frame's fourth argument, which is read; with the call of init_frame left out; and
   the right source without the entry.
3. The argument: sums, differences and products of names and numbers are taken in C, refused in C++. A call, an assignment, ++, a macro's name,
   a comparison are refused in both.
4. The callee: a C name is taken when every declaration shows void, a plain number or a pointer; refused for a struct, a
   typedef's name, no declaration at file scope, two that differ, or a product in a function that only looks like a declaration.
"""
import os, shutil, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from common import *
import ltcg, match, stackargs

VA, CALLEE = '0x00000001413010C0', 0x1412EDC90
img, tmp, fails = Image(settings()['image']), tempfile.mkdtemp(prefix='iblis-stackargs-c-'), []
source = open(os.path.join(HERE, 'ltcg_tests', 'stack_1413010C0.cpp')).read()
table, reviewed = ltcg.table, ltcg.reviewed
with_entry = (lambda partial=False: {**table(partial), CALLEE: dict(dropped=[4])},
              lambda: {**reviewed(), CALLEE: {4}})
without = (lambda partial=False: {k: v for k, v in table(partial).items() if k != CALLEE}, lambda: {k: v for k, v in reviewed().items() if k != CALLEE})


def run(text, entry=True):
    p = os.path.join(tmp, 't.cpp')
    open(p, 'w').write(text)
    ltcg.table, ltcg.reviewed = with_entry if entry else without
    try:
        return match.run(VA, p, img, log=False)
    finally:
        ltcg.table, ltcg.reviewed = table, reviewed


try:
    calls = [m for m in re.finditer(r'^\s*init_frame\(([^;]*)\);', source, re.M)]
    assert len(calls) == 1
    items, close = stackargs.split_list(source, source.index('(', calls[0].start()))
    fourth, fifth = (source[a:b].strip() for a, b in items[3:5])
    assert re.search(r'[+*-]', fifth), fifth
    r = run(source)
    if r['status'] != 'EQUAL' or [(x['callee'], x['argument'], x.get('stack')) for x in r['ltcg']] != [(va_key(CALLEE), 5, True)]:
        fails.append('1: %s %s %s' % (r['status'], r.get('ltcg'), r['problems'][:3]))
    a, b = items[3]
    for what, text, entry in (('another fourth argument', source[:a] + ' ' + fourth + ' + 1' + source[b:], True),
                              ('no call', source[:calls[0].start()] + '\n;' + source[calls[0].end():], True), ('no entry', source, False)):
        r = run(text, entry)
        if r['status'] != 'DIFF':
            fails.append('2: %s: %s' % (what, r['status']))

    head = '#define M g()\nint g(void); int n, m; struct S { int k; } *s;\nvoid F(int a, int b, int c, int d, int e, int f);\nint target(void) { F(1, 2, 3, 4, %s, 6); return n; }\n'
    for arg, c, cpp in (('n', 1, 1), ('n + 1', 1, 0), ('(n + 1) * m - 2', 1, 0), ('2 * (n - m)', 1, 0), ('s->k + n', 1, 0), ('g()', 0, 0), ('n + g()', 0, 0), ('n = 1', 0, 0),
                        ('n++', 0, 0), ('n + ++m', 0, 0), ('--n + 1', 0, 0), ('M + 1', 0, 0), ('(g)(1) + n', 0, 0), ('n < m', 0, 0), ('n + "x"[0]', 0, 0)):
        for is_c, want in ((True, c), (False, cpp)):
            try:
                text, n = stackargs.variant(head % arg, 'F', [4], is_c)
                got = text.count('F(1, 2, 3, 4, 6)') == 1 and 'int d, int f)' in text and n == 6
            except stackargs.Refused:
                got = 0
            if got != want:
                fails.append('3: %s in %s: %s' % (arg, 'C' if is_c else 'C++', 'taken' if got else 'refused'))

    call = '\nint target(int n) { return n; }\n'
    for decl, want in (('void F(int);', 1), ('int F(int);', 1), ('extern unsigned long long F(int);', 1), ('__declspec(noalias) const char* F(int);', 1), ('struct S *F(int);', 1),
                       ('int F(int);\nint F(int);', 1), ('struct S F(int);', 0), ('S F(int);', 0), ('long_t F(int);', 0), ('int F(int);\nstruct S F(int);', 0), ('', 0),
                       ('int g(int a, int b)\n{\n  a = b +\n  a * F(1);\n  return a;\n}', 0), ('struct R { int a; }\nF(int);', 0), ('struct R { int a; } F(int);', 0),
                       ('#define X int \\\n  int\nstruct S F(int);', 0), ('// void F(int);\nstruct S F(int);', 0)):
        if stackargs.c_returns(stackargs.blank(decl + call), 'F') != bool(want):
            fails.append('4: %r: %s' % (decl, 'refused' if want else 'taken'))
finally:
    shutil.rmtree(tmp, ignore_errors=True)
if fails:
    print('\n'.join('FAIL ' + f for f in fails))
    sys.exit(1)
print('ok: in C, a dropped stack argument can be a sum and the callee a plain C function; everything else is refused as before')
