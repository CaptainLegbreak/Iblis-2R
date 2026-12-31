#!/usr/bin/env python3
"""Checks for the pass that moves a call's setups up where a dropped register argument stood (tools/argslots.py). Run after any change to it.

Three functions whose callee drops a register argument and takes stack arguments: 0x140399820 (r9), 0x1403A25D0 (rdx), 0x140AF9F40 (rdx).
1. Each right source is EQUAL, the result names what moved, and without the pass it isn't.
2. Must fail, each a small mistake in the same source: another value in an argument, two arguments swapped, another field, constant or test.
3. Must fail: the right source when the reviewed table lacks the entry, or has it for another argument.
4. Must fail: the right source against an original with one byte changed, 60 places in each function.
5. _layout() on made-up code: what moves and what must stay. Nothing changes places with an instruction that uses what it writes, that
   writes what it uses, or that reads the flags it clears; nothing crosses a label or a call; a setup that reads memory never moves.
6. For random made-up blocks, every register and the stack slots hold the same at the call before and after the move.
"""
import os, random, shutil, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from common import *
import argslots, ltcg, match, regargs

regargs.ENABLED = False                                     # it explains some of the same calls; tools/regargs_test.py runs both

tmp, fails, img = tempfile.mkdtemp(prefix='iblis-argslots-test-'), [], Image(settings()['image'])
SOURCES = {va: open(os.path.join(HERE, 'argslots_tests', 'up_%s.cpp' % va)).read() for va in ('140399820', '1403A25D0', '140AF9F40')}
CALLEE = {'140399820': (0x140399640, 4), '1403A25D0': (0x140397910, 2), '140AF9F40': (0x140AEF300, 2)}
WRONG = {
    '140399820': (('sub_0000000140399640(g,u,', 'sub_0000000140399640(g,owner,'), ('rec->subMissile,0,', 'rec->subMissile+1,0,'),
                  ('MISSILE_EvaluateMissileFormula(g->version,u,owner,', 'MISSILE_EvaluateMissileFormula(g->version,owner,u,')),
    '1403A25D0': (('(g, nullptr, u, target, &damage)', '(g, nullptr, target, u, &damage)'), ('(g, nullptr, u, target, &damage)', '(g, nullptr, u, u, &damage)'),
                  ('result = 3;', 'result = 2;'), ('level > 0', 'level > 1')),
    '140AF9F40': (('szName, nullptr, 1.0f)', 'szName, nullptr, 2.0f)'), ('szName, nullptr, 1.0f)', 'szBuffer, nullptr, 1.0f)'),
                  ('(pMetrics, nullptr, szName, nullptr', '((void*)szName, nullptr, (const char*)pMetrics, nullptr')),
}


def run(va, text, image=None):
    p = os.path.join(tmp, 'candidate.cpp')
    open(p, 'w').write(text)
    return match.run_build('0x' + va, p, image or img, False, 'unit')


def right(res):
    return res['status'] in ('EQUAL', 'INCONSISTENT')


class Changed:
    """The image with one byte of it changed."""
    def __init__(self, rva):
        self.rva = rva

    def __getattr__(self, name):
        return getattr(img, name)

    def read(self, rva, n):
        b = bytearray(img.read(rva, n))
        if rva <= self.rva < rva + len(b):
            b[self.rva - rva] ^= 1 << self.rva % 8
        return bytes(b)


def code(*hexes):
    return list(ltcg._md().disasm(bytes.fromhex(''.join(hexes)), 0))


try:
    for va, text in SOURCES.items():
        res = run(va, text)
        said = ' '.join(res['compared']) if right(res) else str(res['problems'])
        if not right(res) or 'moved up one place' not in said or [r['argument'] for r in res['ltcg'] if r.get('moved_up')] != [CALLEE[va][1]]:
            fails.append('1: %s: %s %s' % (va, res['status'], said[:500]))
        argslots.ENABLED = False
        if right(run(va, text)):
            fails.append('1: %s is equal without the pass' % va)
        argslots.ENABLED = True
        for old, new in WRONG[va]:
            if old not in text:
                fails.append('2: %s: the test has no "%s"' % (va, old))
            elif right(run(va, text.replace(old, new, 1))):
                fails.append('2: %s: equal with "%s"' % (va, new))
        real, (callee, argument) = ltcg.reviewed, CALLEE[va]
        for what, change in (('no entry', None), ('an entry for another argument', {argument % 4})):
            table = {k: v for k, v in real().items() if k != callee}
            if change:
                table[callee] = change
            argslots.ltcg.reviewed = lambda: table
            res = run(va, text)
            if right(res):
                fails.append('3: %s with %s: %s' % (va, what, res['status']))
            argslots.ltcg.reviewed = real
        size, rng = functions()[va_key('0x' + va)]['size'], random.Random(int(va, 16))
        for at in rng.sample(range(size), 60):
            if right(run(va, text, Changed(int(va, 16) - BASE + at))):
                fails.append('4: %s: equal with another byte at +%#x' % (va, at))

    CALL = 'e800000000'
    XOR_EDX, XOR_R9, MOV_EDX_5 = '33d2', '4533c9', 'ba05000000'
    MOV_RCX_R15, MOV_RDX_RBX, MOV_R8D_EDI, LEA_RCX, LOAD_R8 = '498bcf', '488bd3', '448bc7', '488d4c2440', '448b4308'
    STORE_EAX, STORE_RDX, STORE_RCX = '89442420', '4889542428', '48894c2428'
    CMP, SETE_AL, MOVZX_EDI, MOV_R15_RAX, NOP = '83f801', '0f94c0', '400fb6ff', '4c8bf8', '90'
    for what, p, parts, starts, want in (
            ('one setup', 1, (XOR_EDX, STORE_EAX, MOV_RCX_R15), (), [2, 1, 0]),
            ('two setups', 3, (XOR_R9, MOV_RDX_RBX, STORE_EAX, MOV_RCX_R15), (), [1, 3, 2, 0]),
            ('a load between stays', 1, (XOR_EDX, LOAD_R8, MOV_RCX_R15), (), [2, 1, 0]),
            ('an address ends the row', 1, (XOR_EDX, STORE_EAX, LEA_RCX), (), None),
            ('nothing after it', 1, (MOV_RCX_R15, STORE_EAX, XOR_EDX), (), None),
            ('the store reads the register', 1, (XOR_EDX, STORE_RCX, MOV_RCX_R15), (), None),
            ('the store reads the dropped one', 1, (XOR_EDX, STORE_RDX, MOV_RCX_R15), (), None),
            ('its source is written between', 1, (XOR_EDX, MOV_R15_RAX, MOV_RCX_R15), (), None),
            ('the first can, the second can\'t', 3, (XOR_R9, STORE_EAX, MOV_RDX_RBX, MOVZX_EDI, MOV_R8D_EDI), (), [2, 1, 0]),
            ('the flags are read between', 3, (CMP, MOV_EDX_5, SETE_AL, 'eb00'), (), None),
            ('a cleared register would lose the flags', 0, ('b901000000', CMP, SETE_AL, XOR_EDX), (), None),
            ('a label between', 1, (XOR_EDX, STORE_EAX, MOV_RCX_R15), (2,), None),
            ('a call between', 1, (XOR_EDX, CALL, MOV_RCX_R15), (), None)):
        insns = code(*parts, CALL)
        got = argslots._layout(insns, len(insns) - 1, p, set(starts))
        first = got and got[0][0]
        got = got and [i - first for _, i in got]
        if got != want:
            fails.append('5: %s: %s' % (what, got))

    # 6: a small machine: registers and stack slots hold values, a load gives a value made from its address, flags remember what set them
    def play(insns, order):
        state = {r: r for r in argslots.WHOLE.values()}
        state['flags'], slots = 'old', {}
        for i in order:
            ins = insns[i]
            read, write = argslots.uses(ins)
            clears = ins.mnemonic == 'xor'
            seen = tuple(sorted((r, state[r]) for r in read if not clears)) + ((tuple(sorted(slots.items())),) if '[' in ins.op_str and ins.op_str[0] != '[' and 'ptr [' not in ins.op_str.split(',')[0] else ())
            value = (ins.mnemonic, ins.op_str, seen)
            for r in write:
                state[r] = value
            if 'ptr [' in ins.op_str.split(',')[0]:
                slots[ins.op_str.split(',')[0]] = value
        return state, slots
    rng, moved = random.Random(41), 0
    BITS = [XOR_EDX, XOR_R9, MOV_EDX_5, MOV_RCX_R15, MOV_RDX_RBX, MOV_R8D_EDI, LEA_RCX, LOAD_R8, STORE_EAX, STORE_RDX, STORE_RCX, CMP, SETE_AL, MOVZX_EDI,
            MOV_R15_RAX, NOP, '4533c0', '33c9', '488bca', '418bc1', '8bc2', '4c8bca']
    for _ in range(20000):
        insns = code(*[rng.choice(BITS) for _ in range(rng.randint(2, 9))], CALL)
        k = len(insns) - 1
        for p in range(4):
            layout = argslots._layout(insns, k, p, set())
            if not layout:
                continue
            moved += 1
            order = list(range(k))
            for at, i in layout:
                order[at] = i
            before, after = play(insns, range(k)), play(insns, order)
            if sorted(order) != list(range(k)):
                fails.append('6: an instruction is lost')
            if before[1] != after[1] or any(before[0][r] != after[0][r] for r in before[0] if r != 'flags'):
                fails.append('6: another result for %s' % ' | '.join('%s %s' % (i.mnemonic, i.op_str) for i in insns))
    if moved < 1000:
        fails.append('6: only %d blocks where something moves' % moved)
finally:
    shutil.rmtree(tmp, ignore_errors=True)
if fails:
    print('\n'.join('FAIL ' + f for f in fails[:40]))
    sys.exit(1)
print('ok: the setups after a dropped register argument move up with the right source only, and nothing they pass depends on them')
