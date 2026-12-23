#!/usr/bin/env python3
"""Checks for what the dropped-argument pass does after, and besides, taking a setup out (tools/ltcg.py strip()).

  ltcg_layouttest.py

1. 0x1413A8110: with the setup gone the first `je` reaches its target in its short form, once the bytes it loses itself
   are counted: EQUAL.
2. 0x1405BE440: with the setup gone the loop head stands 12 bytes before the next 16-byte line and all the bytes _lead()
   counts fit there, so the compiler doesn't pad it: EQUAL.
3. 0x14016FE50: our compiler sets the dropped argument once before a branch for two calls; hoisted_setup() takes it out
   and the result says so: EQUAL.
4. Must fail: each function with one real change.
   Also 0x14037E960, whose loop head is padded only once the branches before it are short, and 0x1403BE620, where the
   padding pushes the target of a short `je` out of reach, so that it gets its long form.
7. Must fail: those two with any other padding before the loop head, with other nops in it, and with a branch longer or
   shorter than it has to be.
5. _lead() and _pad_bytes() on loops compiled here: every pad our compiler makes is the one they predict.
6. hoisted_setup() on small instruction sequences: accepted when both paths reach a reviewed call; refused for a read, a
   write, an unreviewed callee, a return, an indirect jump or a loop back on one path, a load from memory, and flags the
   setup changes that are used later.
"""
import os, re, subprocess, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from common import *
import capstone
import ltcg

T = os.path.join(HERE, 'ltcg_tests')
CASES = [('1413A8110', '--pThis->nCount;', 'pThis->nCount -= 2;', None),
         ('1405BE440', '++pLast;', 'pLast += 2;', None),
         ('14037E960', 'return 0xffff;', 'return 0xfffe;', None),
         ('1403BE620', 'sub_000000014029D1C0(pPet, 154, 0);', 'sub_000000014029D1C0(pPet, 153, 0);', None),
         ('14016FE50', '            return c;\n        return a;', '            return c;\n        return b;', 'set before a branch for the calls at')]
fails = []


def match(va, src):
    r = subprocess.run([sys.executable, os.path.join(HERE, 'match.py'), '0x' + va, '--src', src, '--scratch'],
                       capture_output=True, text=True)
    return r.stdout + r.stderr


for va, old, new, label in CASES:
    src = os.path.join(T, 'layout_%s.cpp' % va)
    out = match(va, src)
    if not re.search(r'^EQUAL', out, re.M) or (label and label not in out):
        fails.append('%s: expected EQUAL:\n%s' % (va, out[:600]))
    text = open(src).read()
    assert text.count(old) == 1, (va, old, text.count(old))
    bad = os.path.join(T, 'layout_%s_changed.cpp' % va)
    try:
        open(bad, 'w').write(text.replace(old, new))
        out = match(va, bad)
        if re.search(r'^EQUAL', out, re.M) or 'DIFF' not in out:
            fails.append('%s with a real change: expected DIFF:\n%s' % (va, out[:600]))
    finally:
        for f in (bad, bad[:-4] + '.obj', src[:-4] + '.obj'):
            if os.path.exists(f):
                os.remove(f)

# 5: the same loop after 0 to 15 one-byte instructions
LOOPS = ['while (p != e) { g(p, q); ++p; ++q; }', 'while (p != e) { *p = 0x12345678; p += 2; }', 'while (p != e) { h(); ++p; }',
         'while (p != e) { if (*p == 5) return p; ++p; }', 'do { p[1] = p[0] ^ q[4]; p[3] = q[2] * 7; p += 4; q += 3; } while (p != e);',
         'while (*p) ++p;', 'for (int i = 0; i < n; i++) q[i] += p[i * 3];', 'while (p != e) { p[1] = p[0]; q[200] = p[2]; p += 100; }']
text = 'extern "C" void __nop(void);\n#pragma intrinsic(__nop)\nvoid g(int*, int*);\nvoid h();\n'
for k, loop in enumerate(LOOPS):
    for n in range(16):
        text += 'int* f%d_%d(int* p, int* q, int* e, int n) { %s %s return p; }\n' % (k, n, '__nop(); ' * n, loop)
with tempfile.TemporaryDirectory() as d:
    open(os.path.join(d, 't.cpp'), 'w').write(text)
    ok, out = compile_unit(os.path.join(d, 't.cpp'), os.path.join(d, 't.obj'))
    if not ok:
        fails.append('5: ' + str(out)[:300])
    else:
        obj, seen, unpadded = Obj(os.path.join(d, 't.obj')), 0, 0
        for s in obj.functions():
            if not re.match(r'\?f\d+_\d+@', s['name']):
                continue
            insns = list(ltcg._md().disasm(bytes(obj.sections[s['sec'] - 1]['data'][s['value']:]), 0))
            at = {i.address: k for k, i in enumerate(insns)}
            heads = {i.operands[0].imm for i in insns if i.group(capstone.CS_GRP_JUMP) and i.operands[0].imm <= i.address}
            for h in heads:
                k = j = at[h]
                while insns[j - 1].mnemonic == 'nop' and insns[j - 1].size > 1:
                    j -= 1
                here, got = insns[j].address, h - insns[j].address
                want = ltcg._pad_bytes(here, 16, ltcg._lead(insns[k:k + 16]))
                seen += 1
                unpadded += got == 0 and here % 16 != 0
                if got != want:
                    fails.append('5: %s: %d bytes of padding, the rule says %d' % (s['name'], got, want))
        if seen < 100 or unpadded < 20:
            fails.append('5: only %d loops, %d left unpadded' % (seen, unpadded))

# 6: a setup of rcx, `test al, al`, `je L`, a call of A; at L what each case puts there
A, B, C = 0x1000, 0x2000, 0x3000
ltcg.reviewed = lambda: {A: {0}, B: {0, 2}, C: {1}}
CALL = {A: b'\xe8\x01\x00\x00\x00', B: b'\xe8\x02\x00\x00\x00', C: b'\xe8\x03\x00\x00\x00'}
LEA, XOR, LOAD, TEST = bytes.fromhex('488d4c2448'), bytes.fromhex('33c9'), bytes.fromhex('488b4c2448'), bytes.fromhex('84c0')


def sites(setup, other, test=TEST):
    first = CALL[A] + b'\xc3'
    code = setup + test + bytes([0x74, len(first)]) + first
    if other == 'back':
        other = bytes([0xEB, 256 - len(code) - 2])
    insns = list(ltcg._md().disasm(code + other + b'\xc3', 0))
    got = ltcg.hoisted_setup(insns, 0, 0, lambda i: {v: k for k, v in CALL.items()}.get(bytes(i.bytes)) if i.mnemonic == 'call' else None)
    return got and len(got)


for name, got, want in [
        ('both paths reach a reviewed call', sites(LEA, CALL[B]), 2), ('a zero, the flags set again', sites(XOR, CALL[B]), 2),
        ('a read on one path', sites(LEA, bytes.fromhex('488bd1') + CALL[B]), None),
        ('a write on one path', sites(LEA, XOR + CALL[B]), None), ('an unreviewed callee on one path', sites(LEA, CALL[C]), None),
        ('a return on one path', sites(LEA, b'\xc3'), None), ('an indirect jump on one path', sites(LEA, b'\xff\xe0'), None),
        ('an indirect call on one path', sites(LEA, b'\xff\xd0'), None), ('a loop back to the setup', sites(LEA, 'back'), None),
        ('a load from memory', sites(LOAD, CALL[B]), None), ('flags of the setup used', sites(XOR, CALL[B], test=b''), None)]:
    if got != want:
        fails.append('6: %s: %s' % (name, got))

# 7: the two with a layout one step off, made by changing what the pass itself uses
import match as matcher
img = Image(settings()['image'])
bare = ltcg._bare_pad
for va, what, change in [
        ('14037E960', 'no padding', dict(_bare_pad=lambda at, image: 0)),
        ('14037E960', '16 bytes more', dict(_bare_pad=lambda at, image: bare(at, image) and bare(at, image) + 16)),
        ('14037E960', 'one byte less', dict(_bare_pad=lambda at, image: max(0, bare(at, image) - 1))),
        ('14037E960', 'one byte more', dict(_bare_pad=lambda at, image: bare(at, image) and bare(at, image) + 1)),
        ('14037E960', 'other nops', dict(_bare_pad=lambda at, image: -at % 16 if bare(at, image) else 0, NOPS_FOR=lambda n: b'\x90' * n)),
        ('14037E960', 'branches left long', dict(_reaches=lambda d: False)),
        ('14037E960', 'branches of up to 0x60 bytes short', dict(_reaches=lambda d: -0x60 <= d <= 0x60)),
        ('1403BE620', 'no padding', dict(_bare_pad=lambda at, image: 0, _pad_bytes=lambda at, align, lead: 0)),
        ('1403BE620', 'branches of up to 0x60 bytes short', dict(_reaches=lambda d: -0x60 <= d <= 0x60)),
        ('1403BE620', 'the branch out of reach left short', dict(_reaches=lambda d: -0x90 <= d <= 0x8F))]:
    keep = {k: getattr(ltcg, k) for k in change}
    with tempfile.TemporaryDirectory() as d:
        src = os.path.join(d, 'candidate.cpp')
        open(src, 'w').write(open(os.path.join(T, 'layout_%s.cpp' % va)).read())
        try:
            for k, f in change.items():
                setattr(ltcg, k, f)
            got = matcher.run_build('0x' + va, src, img, False, 'unit')['status']
        finally:
            for k, f in keep.items():
                setattr(ltcg, k, f)
        if got != 'DIFF':
            fails.append('7: %s with %s: %s' % (va, what, got))
        got = matcher.run_build('0x' + va, src, img, False, 'unit')['status']
        if got != 'EQUAL':
            fails.append('7: %s as it is: %s' % (va, got))

if fails:
    print('\n'.join(fails))
    sys.exit(1)
print('ok: 5 functions equal, 5 changed ones and 10 wrong layouts refused, %d loops padded as the rule says (%d left unpadded), 11 setup cases' % (seen, unpadded))
