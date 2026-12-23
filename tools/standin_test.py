#!/usr/bin/env python3
"""Checks for the stand-in pass (tools/standin.py): a constant 0 passed for a register argument LTCG dropped. Run after any change to
it, to tools/ltcg.py strip() or to tools/stackargs.py.

0x1412F9680 (PCRE) passes 0 twice for the fourth argument of 0x1412EC570, which the reviewed table drops.
1. EQUAL with the 0 in the source, and the result says what was done: both setups removed are the stand-in's, and the label names them.
2. Must fail: the same source with one other constant in it; and the right source when the table doesn't have the entry, or only
   ltcg_prove.py's file does.
3. The stand-in occurs nowhere in the original's code.
4. What the copy changes, on small units: only a 0 that is a whole argument at the reviewed place, in C and in C++, for a function
   and for a member. Another constant, a 0 at another place and a 0 inside an expression stay.
5. Refused: a callee whose address is taken, two functions of the name, a parameter with a constructor, a returned struct (in C and in
   C++), a reference.
6. The small number: 0x14046E1E0 passes nullptr for the fourth argument of 0x1403B6880, whose verified body is in the unit. The image has the
   order that `lea r9d, [rbx + n]` leaves. EQUAL, and it must fail when that body reads the argument, when the source has one other
   constant, when the reviewed table lacks the entry, and for random changes to the image's bytes.
7. 0x14044EB20 is the same and has a branch that needs its long form once the padding of the loop it passes is there, which only the image shows
   (tools/ltcg.py strip()). EQUAL, and it must fail for random changes to the image's bytes.
"""
import os, random, shutil, struct, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from common import *
import ltcg, match, standin

VA, CALLEE = '0x00000001412F9680', 0x1412EC570
img, tmp, fails = Image(settings()['image']), tempfile.mkdtemp(prefix='iblis-standin-test-'), []
source = open(os.path.join(HERE, 'ltcg_tests', 'table_1412F9680.cpp')).read()
NUMBER = struct.pack('<I', standin.STANDIN)


def write(text):
    p = os.path.join(tmp, 't.cpp')
    open(p, 'w').write(text)
    return p


def copy_of(text, dropped):
    """(how often the stand-in is in target()'s code in the copy, the records), or the reason of a refusal. The callee f is given an address
    and a reviewed entry for this test alone."""
    p = write(text)
    ok, out = compile_unit(p, p[:-4] + '.obj')
    if not ok:
        return 'the unit does not compile: ' + out[-300:]
    obj = Obj(p[:-4] + '.obj')
    f = [s for s in obj.functions() if undecorate_base(s['name']) == 'target'][0]
    real, ltcg.reviewed = ltcg.reviewed, lambda: {0x140001000: {dropped}}
    try:
        new, recs = standin.attempt(p, obj, f, lambda s: 0x140001000 if undecorate_base(s['name']).split('::')[-1] == 'f' else None)
    except standin.Refused as e:
        return str(e)
    finally:
        ltcg.reviewed = real
    if new is None:
        return 0, 0
    f = [s for s in new.functions() if undecorate_base(s['name']) == 'target'][0]
    return new.sections[f['sec'] - 1]['data'].count(NUMBER), sum(r['zeros'] for r in recs)


try:
    # 1
    r = match.run(VA, write(source), img, log=False)
    if r['status'] != 'EQUAL' or [(x['callee'], x['argument'], x['removed']) for x in r['ltcg']] != [(va_key(CALLEE), 4, 'mov r9d, %#x' % standin.STANDIN)] * 2:
        fails.append('1: %s %s %s' % (r['status'], r.get('ltcg'), r['problems'][:2]))
    if r.get('standin') != [dict(callee=va_key(CALLEE), name='sub_%016X' % CALLEE, argument=4, zeros=2, number=standin.STANDIN)] or not any('in place of the 0' in n for n in r['compared']):
        fails.append('1: the result does not say it: %s' % r.get('standin'))

    # 2
    at = source.index('OP_FLAGS(', source.index('#define OP_FLAGS') + 20)
    assert ', 0, ' in source[at:source.index('\n', at)]
    end = source.index('\n', at)
    line = source[at:end]
    r = match.run(VA, write(source[:at] + line.replace(', 0, ', ', 0, 1 + ', 1) + source[end:]), img, log=False)
    if r['status'] != 'DIFF' or not any('stand-in' in p and 'not tried' not in p for p in r['problems']):
        fails.append('2: another constant: %s %s' % (r['status'], r['problems'][:3]))
    table, reviewed = ltcg.table, ltcg.reviewed
    try:
        less = {k: v for k, v in reviewed().items() if k != CALLEE}
        ltcg.reviewed = lambda: less
        r = match.run(VA, write(source), img, log=False)
        if r['status'] != 'DIFF':
            fails.append('2: an entry that is not reviewed: %s' % r['status'])
        ltcg.table = lambda partial=False: {k: v for k, v in table(partial).items() if k != CALLEE}
        r = match.run(VA, write(source), img, log=False)
        if r['status'] != 'DIFF':
            fails.append('2: no entry: %s' % r['status'])
    finally:
        ltcg.table, ltcg.reviewed = table, reviewed

    # 3
    for name, va, size in [s[:3] for s in img.secs]:
        if name == '.text' and NUMBER in img.read(va, size):
            fails.append('3: %#x is in the original' % standin.STANDIN)

    # 4
    C = '// iblis: lang:c\n'
    for what, text, dropped, want in (
            ('a function', 'int f(int, long long, int);\nint target(int n) { return f(n, 0, 0) + f(0, (0), 0); }', 1, (2, 2)),
            ('C', C + 'int f(int, long long, int);\nint target(int n) { return f(n, 0, 0) + f(0, (0), 0); }', 1, (2, 2)),
            ('C, void', C + 'void f(int, long long, int);\nint target(int n) { f(n, 0, 0); return 1; }', 1, (1, 1)),
            ('in macros', '#define G(x) f((x), Z, 1)\n#define Z 0u\nint f(int, unsigned, int);\nint target(int n) { return G(n) + G(0); }', 1, (2, 2)),
            ('a member', 'struct S { int f(int, char*); };\nint target(S* s) { return s->f(0, nullptr); }', 2, (1, 1)),
            ('a const member', 'struct S { int f(int, int) const; };\nint target(S* s) { return s->f(0, 7); }', 1, (1, 1)),
            ('a ?: and a pointer to a struct', 'struct S; int f(S*, int);\nint target(int n) { return n ? f(0, 1) : 2; }', 0, (1, 1)),
            ('another constant', 'int f(int, int);\nint target(int n) { return f(n, 3); }', 1, (0, 0)),
            ('a 0 elsewhere', 'int f(int, int);\nint target(int n) { return f(0, n); }', 1, (0, 0)),
            ('a body', '__declspec(noinline) int f(int a, int b) { return b ? a : 2; }\nint target(int n) { return f(n, 0); }', 1, (1, 1)),
            ('a const body', 'struct S { int n; __declspec(noinline) int f(int b) const { return b ? n : 2; } };\nint target(S* s) { return s->f(0); }', 1, (1, 1)),
            ('an expression', 'int f(int, int);\nint target(int n) { return f(n, 0 + 1) + f(n, n ? 0 : 1); }', 1, (0, 0))):
        got = copy_of(text, dropped)
        if got != want:
            fails.append('4: %s: %s, expected %s' % (what, got, want))

    # 5
    for what, text, dropped, want in (
            ('an address', 'int f(int, int); extern int (*g)(int, int);\nint target(int n) { g = f; return f(n, 0); }', 1, 'without a call'),
            ('an overload', 'int f(int, int); int f(int, char*);\nint target(int n) { return f(n, 0) + f(n, "x"); }', 1, 'two functions'),
            ('an overload not called', 'int f(int, int); int f(int, char*);\nint target(int n) { return f(n, 0); }', 1, 'does not compile'),
            ('another class', 'struct S { int f(int); }; struct T { int n; int f(int b) { return b ? n : 2; } };\nint target(S* s, T* t) { return s->f(0) + t->f(0); }', 1, 'two functions'),
            ('a constructor', 'extern int g; struct P { int n; P(int x) : n(x) { if (x) g = 1; } };\nint f(int, P);\nint target(int n) { return f(n, 0); }', 1, 'does not compile'),
            ('a returned struct', 'struct R { int a[9]; };\nR f(int, int);\nint target(int n) { return f(n, 0).a[1]; }', 1, 'does not compile'),
            ('a returned struct in C', C + 'struct R { int a[9]; };\nstruct R f(int, int);\nint target(int n) { struct R r = f(n, 0); return r.a[1]; }', 1, 'does not compile'),
            ('a reference', 'int f(int, const int&);\nint target(int n) { return f(n, 0); }', 1, 'does not compile')):
        got = copy_of(text, dropped)
        if not isinstance(got, str) or want not in got:
            fails.append('5: %s: %s, expected "%s"' % (what, got, want))
    # 6 and 7
    class Changed:
        """the image with one byte of the function changed"""
        def __init__(self, at, by):
            self.at, self.by = at, by
        def __getattr__(self, name):
            return getattr(img, name)
        def read(self, rva, size):
            d = bytearray(img.read(rva, size))
            if rva <= self.at < rva + size:
                d[self.at - rva] ^= self.by
            return bytes(d)

    rng = random.Random(14)
    for va in ('0x000000014046E1E0', '0x000000014044EB20'):
        n = '6' if '46E1E0' in va else '7'
        text = open(os.path.join(HERE, 'ltcg_tests', 'zero_%s.cpp' % short(va))).read()
        r = match.run(va, write(text), img, log=False)
        recs = [x for x in r.get('standin') or [] if x['callee'] == va_key(0x1403B6880)]
        if r['status'] != 'EQUAL' or len(recs) != 1 or recs[0]['number'] not in standin.SMALL \
                or not any(x['removed'].startswith('lea r9d, [rbx + 0x') and int(x['callee'], 16) == 0x1403B6880 for x in r['ltcg']):
            fails.append('%s: %s %s %s' % (n, r['status'], r.get('standin'), r['problems'][:4]))
        size = functions()[va]['size']
        for i in range(6):
            at, by = rng.randrange(size), rng.randrange(1, 256)
            r = match.run(va, write(text), Changed(int(va, 16) - BASE + at, by), log=False)
            if r['status'] in ('EQUAL', 'INCONSISTENT'):
                fails.append('%s: equal with the byte at +%#x changed by %#x' % (n, at, by))
        if n == '7':
            continue
        call, body = 'nSkill, nullptr, &nMode', 'nSkill, pUnused, pMode, pX, pY);'
        assert text.count(call) == 1 and text.count(body) == 1
        for what, other in (('a body that reads the argument', text.replace(body, body + '\n    if (pUnused) return nMonster;')),
                            ('another constant', text.replace('return -1;', 'return -2;'))):
            assert other != text
            r = match.run(va, write(other), img, log=False)
            if r['status'] in ('EQUAL', 'INCONSISTENT'):
                fails.append('6: %s: %s' % (what, r['status']))
        try:
            less = {k: v for k, v in reviewed().items() if k != 0x1403B6880}
            ltcg.reviewed = lambda: less
            r = match.run(va, write(text), img, log=False)
            if r['status'] in ('EQUAL', 'INCONSISTENT'):
                fails.append('6: an entry that is not reviewed: %s' % r['status'])
        finally:
            ltcg.reviewed = reviewed
    left = [f for f in os.listdir(tmp) if f.startswith('standin')]
    if left:
        fails.append('left behind: %s' % left)
finally:
    shutil.rmtree(tmp, ignore_errors=True)
if fails:
    print('\n'.join('FAIL ' + f for f in fails))
    sys.exit(1)
print('ok: a 0 passed for a dropped argument is compiled as a number that leaves no trace, and nothing else is changed')
