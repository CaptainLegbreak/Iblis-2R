#!/usr/bin/env python3
"""Checks for the dropped stack argument pass (tools/stackargs.py). Run after any change to it.

0x14080B450 calls 0x1407E7F60, whose fifth argument (the first on the stack) the reviewed table drops; a sixth follows it.
1. The right source is EQUAL, and the result names the argument.
2. Must fail, each a small mistake in the same source: another buffer size, another later argument, the arguments on
   either side of the dropped one swapped, a later argument too many, the parameter missing from the source, and a
   check of the result with another limit.
3. Must fail: the right source when the reviewed table lacks the entry.
4. Refused: an argument that calls something, one that assigns, a callee with a body in the unit, a callee whose address is
   taken, a default argument, a template list, calls inside one another. A plain edit keeps every line where it was.
5. Refused: a callee whose list in the source doesn't count its arguments (one that returns a struct, const or not, or a
   member) or doesn't say (extern "C").
"""
import os, sys, tempfile, shutil
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from common import *
import ltcg, match, stackargs

stackargs.ENABLED = True

VA, CALLEE = '0x14080B450', 0x1407E7F60
BASE = open(os.path.join(HERE, 'ltcg_tests', 'stack_14080B450.cpp')).read()
tmp, fails, img = tempfile.mkdtemp(prefix='iblis-stackargs-test-'), [], Image(settings()['image'])


def run(text):
    p = os.path.join(tmp, 'candidate.cpp')
    open(p, 'w').write(text)
    return match.run_build(VA, p, img, False, 'unit')


def edit(*pairs):
    text = BASE
    for a, b in pairs:
        assert a in text, a
        text = text.replace(a, b)
    return text


try:
    res = run(BASE)
    said = ' '.join(res['compared']) if res['status'] == 'EQUAL' else str(res['problems'])
    if res['status'] != 'EQUAL' or [(r['callee'], r['argument'], r.get('stack')) for r in res['ltcg']] != [(va_key(CALLEE), 5, True)] \
            or 'compiled without 1 dropped stack argument' not in said:
        fails.append('1: %s: %s' % (res['status'], said[:600]))
    if os.listdir(tmp) != ['candidate.cpp'] and set(os.listdir(tmp)) != {'candidate.cpp', 'candidate.obj'}:
        fails.append('1: files left behind: %s' % os.listdir(tmp))
    WRONG = {
        'another buffer size': [('sizeof(pText->szText)', '0x81')],
        'another later argument': [('nullptr, pArgs)', 'nullptr, (va_list)szFormat)')],
        'neighbours swapped': [('szFormat, nullptr, pArgs)', 'pArgs, nullptr, (va_list)szFormat)')],
        'a later argument too many': [('void* pUnused, va_list pArgs)', 'void* pUnused, va_list pArgs, int nMore)'), ('nullptr, pArgs)', 'nullptr, pArgs, 0)')],
        'the parameter missing': [('void* pUnused, va_list pArgs)', 'va_list pArgs)'), ('nullptr, pArgs)', 'pArgs)')],
        'another limit': [('nWritten > 0x7F', 'nWritten > 0x7E')],
    }
    for what, pairs in WRONG.items():
        r = run(edit(*pairs))
        if r['status'] != 'DIFF':
            fails.append('2: %s: %s %s' % (what, r['status'], r['problems'][:2]))
    real = ltcg.reviewed
    ltcg.reviewed = lambda: {k: v for k, v in real().items() if k != CALLEE}
    r = run(BASE)
    ltcg.reviewed = real
    if r['status'] != 'DIFF':
        fails.append('3: %s without the entry in the reviewed table' % r['status'])
    DECL = 'int F(int a, int b, int c, int d, int e, int f);   // 0x0000000000000001\n'
    REFUSE = {
        'an argument that calls': DECL + 'int g() { return F(1, 2, 3, 4, h(), 6); }',
        'an argument that assigns': DECL + 'int g(int x) { return F(1, 2, 3, 4, x = 5, 6); }',
        'an argument that counts': DECL + 'int g(int x) { return F(1, 2, 3, 4, x++, 6); }',
        'a body': 'int F(int a, int b, int c, int d, int e, int f) { return a; }\nint g() { return F(1, 2, 3, 4, 5, 6); }',
        'an address': DECL + 'int g() { int (*p)(int, int, int, int, int, int) = F; return F(1, 2, 3, 4, 5, 6); }',
        'a default': DECL.replace('int f)', 'int f = 1)') + 'int g() { return F(1, 2, 3, 4, 5, 6); }',
        'a template list': DECL + 'int g() { return F(1, 2, T<3, 4>::n, 4, 5, 6); }',
        'nested calls': DECL + 'int g() { return F(1, F(1, 2, 3, 4, 5, 6), 3, 4, 5, 6); }',
        'a short list': 'int F(int a, int b, int c, int d);\nint g() { return F(1, 2, 3, 4); }',
        'variadic': 'int F(int a, int b, int c, int d, int e, ...);\nint g() { return F(1, 2, 3, 4, 5, 6); }',
        'a macro': DECL + '#define G F(1, 2, 3, 4, 5, 6)\nint g() { return G; }',
        'no declaration': 'int g() { return F(1, 2, 3, 4, 5, 6); }',
    }
    for what, text in REFUSE.items():
        try:
            out = stackargs.variant(text, 'F', [4])
            fails.append('4: %s was edited: %s' % (what, out))
        except stackargs.Refused:
            pass
    text = DECL + '// F(1, 2) in a comment\nint g(int x)\n{\n    if (x)\n        F(1, 2, 3,\n          4,\n          0, x);\n    return F(1, "a,b(", h(3, 4), \',\', nullptr, x);\n}\n'
    out, n = stackargs.variant(text, 'F', [4])
    if n != 6 or out.count('\n') != text.count('\n') or 'int d, int f);' not in out or 'h(3, 4), \',\', x);' not in out or '// F(1, 2) in a comment' not in out:
        fails.append('4: the plain edit: %s' % out)
    RETURNS = {
        'a plain callee': ('int F(int a, int b, int c, int d, int e, int f);', 'F', True),
        'a struct': ('struct S { int x[4]; }; S F(int a, int b, int c, int d, int e, int f);', 'F', False),
        'a const struct': ('struct S { int x[4]; }; const S F(int a, int b, int c, int d, int e, int f);', 'F', False),
        'a class': ('class S { int x[4]; }; const S F(int a, int b, int c, int d, int e, int f);', 'F', False),
        'a member': ('struct S { int F(int a, int b, int c, int d, int e, int f); }; extern S s;', 's.F', False),
        'extern "C"': ('extern "C" int F(int a, int b, int c, int d, int e, int f);', 'F', False),
        'a pointer to a struct': ('struct S; const S* F(int a, int b, int c, int d, int e, int f);', 'F', True),
    }
    for what, (decl, name, taken) in RETURNS.items():
        p = os.path.join(tmp, 'returns.cpp')
        open(p, 'w').write('%s\nvoid g() { %s(1, 2, 3, 4, 5, 6); }\n' % (decl, name))
        ok, out = compile_unit(p, p[:-4] + '.obj')
        assert ok, out
        obj = Obj(p[:-4] + '.obj')
        g = next(f for f in obj.functions() if undecorate_base(f['name']) == 'g')
        try:
            got = stackargs.wanted(obj, g, lambda sym: CALLEE if undecorate_base(sym['name']).split('::')[-1] == 'F' else None)
        except stackargs.Refused:
            got = None
        if bool(got) != taken:
            fails.append('5: %s: %s' % (what, got))
finally:
    shutil.rmtree(tmp, ignore_errors=True)
if fails:
    print('\n'.join('FAIL ' + f for f in fails))
    sys.exit(1)
print('ok: a dropped stack argument matches with the right source only, and nothing but a plain edit is made')
