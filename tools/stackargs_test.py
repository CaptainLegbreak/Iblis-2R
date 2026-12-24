#!/usr/bin/env python3
"""Checks for the dropped stack argument pass (tools/stackargs.py). Run after any change to it.

0x14079A330 calls 0x140776E40, whose fifth argument (the first on the stack) the reviewed table drops; a sixth follows it.
1. The right source is EQUAL, and the result names the argument.
2. Must fail, each a small mistake in the same source: another buffer size, another later argument, the arguments on
   either side of the dropped one swapped, a later argument too many, the parameter missing from the source, and a
   check of the result with another limit.
3. Must fail: the right source when the reviewed table lacks the entry.
4. Refused: an argument that calls something, one that assigns, a callee with a body in the unit, a callee whose address is
   taken, a default argument, a template list, calls inside one another. A plain edit keeps every line where it was.
5. Refused: a callee whose list in the source doesn't count its arguments (one that returns a struct, const or not, or a
   member) or doesn't say (extern "C").
6. 0x14046CEB0 calls 0x14046CE00 with seven arguments and the fifth unused: the original's frame has room for all seven.
   EQUAL, and the result says so. Must fail: with another constant or an argument less in the source, without room(), and
   with a frame 0x10 too large.
7. room() against the compiler: for functions where only the unused argument's own setup differs, the unit without that
   setup (ltcg.strip) and the copy after room() and shift() are the same bytes, unwind records included. Among them saves
   that come later (chained records), a stack cookie, 16-byte locals, a loop, and arguments that don't change the room.
   7b: the same where a displacement needs a longer instruction: from rsp past 0x7F, under a jump, with a small frame that
   becomes a large one in the unwind record, and in a function that reaches its locals from rbp.
8. room() refuses: code that moves before a jump table, a frame made by alloca, an exception handler, other pushes, and a
   difference its arguments don't explain.
9. 0x141002EC0 (a longer displacement, no loop, no jump) and 0x140418E90 (the same with rbp as the frame register) are EQUAL.
   Must fail: small mistakes in their sources, a frame 0x10 too large, and every far local reached from rsp.
10. A register argument before the stack argument goes with it (0x1409483E0), the frame is measured with a number where the unit
   keeps a 0 in a saved register (0x14048AD80), and the padding before a loop head is made again (0x1403873A0): EQUAL. Must
   fail: small mistakes in their sources, no third copy, the padding left as it was, and a table entry without the register.
"""
import os, sys, tempfile, shutil
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from common import *
import ltcg, match, stackargs

stackargs.ENABLED = True

VA, CALLEE = '0x14079A330', 0x140776E40
BASE = open(os.path.join(HERE, 'ltcg_tests', 'stack_14079A330.cpp')).read()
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
    VA6, FIFTH = '0x14046CEB0', open(os.path.join(HERE, 'ltcg_tests', 'stack_14046CEB0.cpp')).read()

    def run6(text):
        p = os.path.join(tmp, 'candidate.cpp')
        open(p, 'w').write(text)
        return match.run_build(VA6, p, img, False, 'unit')
    res = run6(FIFTH)
    if res['status'] != 'EQUAL' or not all('keeps the room of the arguments left out (0x10 bytes)' in r['removed'] for r in res['ltcg']):
        fails.append('6: %s: %s' % (res['status'], res['problems'][-1:]))
    for what, a, b in (('another constant', '100, 15)', '100, 14)'), ('two modes swapped', '100, 15)', '15, 100)'),
                       ('the argument missing', 'int query, int, ', 'int query, '), ('one call less', ', 100, 1)', ', 100, 15)')):
        assert a in FIFTH
        text = FIFTH.replace(a, b)
        if what == 'the argument missing':
            text = text.replace(' (int)(long long)pGame,', '')
        r = run6(text)
        if r['status'] == 'EQUAL':
            fails.append('6: EQUAL with %s' % what)
    real_room = stackargs.room
    for what, other in (('without room()', lambda u, us, new, *a: (new, 0)),
                        ('with room() twice', lambda u, us, new, ns, m, f: _twice(u, us, new, ns, m, f))):
        def _twice(u, us, new, ns, m, f):
            one, d = real_room(u, us, new, ns, m, f)
            keep, stackargs._frame = stackargs._frame, lambda o, s, real=stackargs._frame: (real(o, s) if o is not u else real(u, s)[:3] + (real(u, s)[3] + 0x10,))
            try:
                return real_room(u, us, one, one.symbols[ns['idx']], m + 2, f + 2)
            finally:
                stackargs._frame = keep
        stackargs.room = other
        r = run6(FIFTH)
        stackargs.room = real_room
        if r['status'] != 'DIFF':
            fails.append('6: %s %s' % (r['status'], what))
    # 7 and 8: h() calls f(), whose arguments `drop` (counted from 0) are unused
    HEAD = '#include <xmmintrin.h>\n#include <malloc.h>\nvoid use(void*); long long k(long long, long long); void six(%s);\n' % ', '.join(['long long'] * 6)

    def pair(body, args, drop, params='long long a, long long b, long long c, long long d'):
        """(unit, its h, copy, its h, number of arguments) for h with `f(...)` written as CALL in the body."""
        out = []
        for left in (range(len(args)), [i for i in range(len(args)) if i not in drop]):
            p = os.path.join(tmp, 'room.cpp')
            open(p, 'w').write(HEAD + 'void f(%s);\nlong long h(%s)\n{\n    long long r = 0;\n    %s\n    return r;\n}\n' % (
                ', '.join(['long long'] * len(left)), params, body.replace('CALL', 'f(%s)' % ', '.join(args[i] for i in left))))
            ok, said = compile_unit(p, p[:-4] + '.obj')
            assert ok, said
            o = Obj(p[:-4] + '.obj')
            out += [o, next(s for s in o.functions() if undecorate_base(s['name']) == 'h')]
        return out + [len(args)]

    def bytes_of(o, s):
        a, b = stackargs._span(o, s)
        recs = [bytes(o.sections[o.symbols[r[1]]['sec'] - 1]['data']) for t in o.sections if t['name'] == '.pdata'
                for r in t['relocs'] if r[0] % 12 == 8 and o.symbols[t['relocs'][0][1]]['sec'] == s['sec']]
        return bytes(o.sections[s['sec'] - 1]['data'][a:b]), sorted(recs)
    F = 0x140001000
    mark = lambda sym: F if undecorate_base(sym['name']) == 'f' else None
    SAME = {
        'no locals': (0x10, 'CALL; if (b) r += k(1, 2);', ['0', '-1', '1', '0', '0'], [4]),
        'two of seven': (0x10, 'CALL; if (b) r += k(1, 2);', ['-1', '1', '1', '-1', '0', 'a', '-1'], [4, 5]),
        'a local': (0x10, 'int x; if (b) r += k(1, 2); CALL; r += k(c, 4); use(&x);', ['0', 'c', '1', 'c', '0'], [4]),
        'a 16-byte local and more room': (0x20, 'int x[40]; __m128 y; if (b) r += k(1, 2); CALL; use(&x); use(&y); r += k(a, 0);',
                                          ['0', '-1', '1', 'c', '0', '0', 'a'], [4, 5, 6]),
        'a loop and later saves': (0x10, 'long long x; double y; int z[40]; for (int i = 0; i < (int)d; i++) r += k(i, r); CALL; use(&z); use(&y); use(&x);',
                                   ['1', '0', '0', '-1', '1', '1', 'a', '-1', '1', 'a', '0'], [6]),
        'a buffer with a cookie': (0x10, 'int x[40]; double y; int z; char w[24]; if (b) r += k(1, 2); use(&y); use(&z); CALL; use(&x); r += k((long long)c, 5); use(&w);',
                                   ['-1', '-1', '1', '-1', '0', '0', '(long long)b', '0'], [4, 7], 'long long a, int b, void* c, int d, long long e, int g'),
        'another call needs the room': (0, 'six(1, d, 0, 1, 0, -1); CALL; if (b) r += k(1, 2); r += k(b, 3);', ['a', '0', 'd', '1', 'a'], [4]),
    }
    for what, (larger, body, args, drop, *params) in SAME.items():
        u, us, c, cs, n = pair(body, args, drop, *params)
        try:
            got, d = stackargs.room(u, us, c, cs, n, n - len(drop))
            got, _ = stackargs.shift(got, got.symbols[cs['idx']], mark, F, drop, n)
        except stackargs.Refused as e:
            fails.append('7: %s: refused, %s' % (what, e))
            continue
        want, _ = ltcg.strip(u, us, mark, {F: {'dropped': drop}})
        if d != larger or want is None or bytes_of(want, want.symbols[us['idx']]) != bytes_of(got, got.symbols[cs['idx']]):
            fails.append('7: %s: %#x bytes more, %s' % (what, d, 'nothing taken out of the unit' if want is None else 'not the same function'))
    # 7b: the same where a displacement needs a longer instruction, so the code behind it moves
    MANY = ''.join('v%d = (int)k(v%d, v%d); use(&v%d); ' % (i, (i + 3) % 12, (i + 5) % 12, i) for i in range(12))
    LONGER = {
        'an address past 0x7F': (0x10, 'int x[17]; use(&x); CALL; use(&x[16]);', ['0', '-1', '1', '0', '0'], [4], False),
        'a jump over it': (0x10, 'int x[20]; int y; use(&x); use(&y); if (b) { CALL; use(&x[1]); r += k(y, 2); } use(&x[18]); r += k(y, x[18]);',
                           ['5', '6', '7', '8', '9'], [4], False),
        'a small frame that becomes a large one': (0x10, 'int x[16]; use(&x); CALL; use(&x[13]);', ['0', '-1', '1', '0', '0'], [4], False),
        'rbp': (0x10, 'int x[92]; int ' + ', '.join('v%d = (int)a' % i for i in range(12)) + '; use(&x); ' + MANY + 'CALL; use(&x[73]); use(&x[74]); if (b) use(&x[75]); ' + MANY, ['0', '-1', '1', '0', '0'], [4], True),
    }
    for what, (larger, body, args, drop, framed) in LONGER.items():
        u, us, c, cs, n = pair(body, args, drop)
        try:
            insns, depths, pushed, frame = stackargs._frame(c, cs)
            rbp = stackargs._rbp(insns, depths, frame + 8 * len(pushed), frame)
            got, d = stackargs.room(u, us, c, cs, n, n - len(drop))
            got, _ = stackargs.shift(got, got.symbols[cs['idx']], mark, F, drop, n)
        except stackargs.Refused as e:
            fails.append('7b: %s: refused, %s' % (what, e))
            continue
        want, _ = ltcg.strip(u, us, mark, {F: {'dropped': drop}})
        one, two = bytes_of(want, want.symbols[us['idx']]), bytes_of(got, got.symbols[cs['idx']])
        if (rbp is not None) != framed or len(two[0]) <= len(bytes_of(c, cs)[0]):
            fails.append('7b: %s: the case is not what it says' % what)
        if d != larger or one != two:
            fails.append('7b: %s: %#x bytes more, not the same function' % (what, d))
    REFUSED = {
        'jump table': ('int x[17]; use(&x); CALL; use(&x[16]); switch (d) { case 0: r = k(1, 2); break; case 1: r = k(2, a); break; case 2: r = k(a, 7); break; case 3: use(0); break; case 4: r = k(b, 1); break; case 5: use(&x[3]); break; case 6: r = 9; break; }',
                       ['0', '-1', '1', '0', '0'], [4]),
        'frame': ('use(_alloca(a)); CALL;', ['0', '-1', '1', '0', '0'], [4]),
        'handler': ('__try { CALL; } __except (1) { r = 1; }', ['0', '1', '1', '0', '0'], [4]),
        'pushes other registers': ('__m128 x; use(&x); if (b) r += k(1, 2); if (b) r += k(1, 2); CALL;', ['-1', '-1', '1', 'c', '0', '0', 'a', '0', '0', 'a'], [4, 6, 9]),
    }
    for why, (body, args, drop) in REFUSED.items():
        u, us, c, cs, n = pair(body, args, drop)
        try:
            d = stackargs.room(u, us, c, cs, n, n - len(drop))[1]
            fails.append('8: %s: accepted, %#x' % (why, d))
        except stackargs.Refused as e:
            if why not in str(e):
                fails.append('8: %s: refused for another reason: %s' % (why, e))
    u, us, c, cs, n = pair('CALL; if (b) r += k(1, 2);', ['0', '-1', '1', '0', '0'], [4])
    for most, fewest in ((4, 4), (5, 5), (3, 2)):
        try:
            fails.append('8: %d and %d arguments accepted: %#x' % (most, fewest, stackargs.room(u, us, c, cs, most, fewest)[1]))
        except stackargs.Refused:
            pass
    # 9: two functions whose displacements need longer instructions
    WIDE = {
        '0x141002EC0': (('another count', '&tResult, pSource->nCount, 0};\n    Range_141002EC0 tSecond', '&tResult, 0, 0};\n    Range_141002EC0 tSecond'),
                        ('the ranges swapped', '(&tFirst), reinterpret_cast<void*>(&tSecond)', '(&tSecond), reinterpret_cast<void*>(&tFirst)'),
                        ('a member more', 'int nD;   // 0x0C', 'int nD;   // 0x0C\n    int nE[4];'),
                        ('the argument missing', ', bool nDropped, ', ', ')),
        '0x140418E90': (('another filter', '0x8583', '0x8587'), ('another flag', 'dwHitFlags |= 1', 'dwHitFlags |= 2'),
                        ('two arguments swapped', '&tArgs, nFlags);', '&tArgs, nRange);')),
    }

    def runw(va, text):
        p = os.path.join(tmp, 'candidate.cpp')
        open(p, 'w').write(text)
        return match.run_build(va, p, img, False, 'unit')
    for va, wrong in WIDE.items():
        text = open(os.path.join(HERE, 'ltcg_tests', 'stack_%s.cpp' % va[2:])).read()
        r = runw(va, text)
        # INCONSISTENT: the bytes are equal and only a name or prototype differs from the verified tree's, which may change
        if r['status'] not in ('EQUAL', 'INCONSISTENT') or not all('(0x10 bytes)' in x['removed'] for x in r['ltcg'] if x.get('stack')):
            fails.append('9: %s: %s %s' % (va, r['status'], r['problems'][-1:]))
        for what, a, b in wrong:
            assert a in text, a
            bad = text.replace(a, b)
            if what == 'the argument missing':
                bad = bad.replace('nFlags, nFlags, pExtra', 'nFlags, pExtra')
            r = runw(va, bad)
            if r['status'] != 'DIFF':
                fails.append('9: %s: %s with %s' % (va, r['status'], what))
        reach, stackargs._reach = stackargs._reach, lambda i, at, rb, real=stackargs._reach: real(i, at + 0x10, rb)
        r = runw(va, text)
        stackargs._reach = reach
        if r['status'] != 'DIFF':
            fails.append('9: %s: %s with every local 0x10 too high' % (va, r['status']))
        if va == '0x140418E90':
            reach, stackargs._reach = stackargs._reach, lambda i, at, rb, real=stackargs._reach: \
                real(i, at, rb) if i.disp > 0x7F or at <= 0x7F else real(i, at, None)
            r = runw(va, text)
            stackargs._reach = reach
            if r['status'] != 'DIFF':
                fails.append('9: %s: %s with a far local reached from rsp' % (va, r['status']))
    LEFT = {
        '0x1409483E0': (('the context swapped with the request', 'pContext, tRequest, nullptr, 0)', 'this, tRequest, nullptr, 0)'),
                        ('no result', 'const bool bDone =', 'const bool bDone = true ||')),
        '0x14048AD80': (('another mode', 'tUnit.p, 0, 1, 0, 0)', 'tUnit.p, 0, 1, 1, 0)'),),
        '0x1403873A0': (('another mask', '2, 0x100, &pRoom', '2, 0x101, &pRoom'), ('another size', '2, 0x100, &pRoom', '3, 0x100, &pRoom')),
    }
    for va, wrong in LEFT.items():
        text = open(os.path.join(HERE, 'ltcg_tests', 'stack_%s.cpp' % va[2:])).read()
        r = runw(va, text)
        if r['status'] != 'EQUAL' or not any(x.get('stack') for x in r['ltcg']):
            fails.append('10: %s: %s %s' % (va, r['status'], r['problems'][-1:]))
        for what, a, b in wrong:
            assert a in text, a
            r = runw(va, text.replace(a, b))
            if r['status'] != 'DIFF':
                fails.append('10: %s: %s with %s' % (va, r['status'], what))
    text = {va: open(os.path.join(HERE, 'ltcg_tests', 'stack_%s.cpp' % va[2:])).read() for va in LEFT}
    whole, stackargs._compiled = stackargs._compiled, lambda src, t, name, tag, real=stackargs._compiled: \
        real(src, t if tag != 'stackroom' else 'int nothing;\n', name, tag)
    if runw('0x14048AD80', text['0x14048AD80'])['status'] != 'DIFF':
        fails.append('10: 0x14048AD80 is equal without the copy that passes a number')
    stackargs._compiled = whole
    pad, ltcg._pad_bytes = ltcg._pad_bytes, lambda at, align, lead: 4
    if runw('0x1403873A0', text['0x1403873A0'])['status'] != 'DIFF':
        fails.append('10: 0x1403873A0 is equal with other padding')
    ltcg._pad_bytes = pad
    table = ltcg.reviewed
    ltcg.reviewed = lambda: {k: v - {3} for k, v in table().items()}
    if runw('0x1409483E0', text['0x1409483E0'])['status'] != 'DIFF':
        fails.append('10: 0x1409483E0 is equal without the entry of its register argument')
    ltcg.reviewed = table
finally:
    shutil.rmtree(tmp, ignore_errors=True)
if fails:
    print('\n'.join('FAIL ' + f for f in fails))
    sys.exit(1)
print('ok: a dropped stack argument matches with the right source only, nothing but a plain edit is made, and the frame keeps\n    the room of the arguments left out')
