#!/usr/bin/env python3
"""Checks for the pass that leaves a dropped register argument out of a call (tools/regargs.py). Run after any change to it.

0x1401F7C30 calls FOG_DisplayHalt twice, whose second argument (rdx) the reviewed table drops; two more follow it.
1. The right source is EQUAL, and the result names the argument.
2. Must fail, each a small mistake in the same source: another value in the first, third or fourth argument, the arguments on
   either side of the dropped one swapped, the two after it swapped, an argument that is left out by the source itself.
3. Must fail: the right source when the reviewed table lacks the entry, or has it for another argument.
4. around_call() on made-up code. Accepted: setups in any order, one that builds on another's register. Refused: a register that is used for
   something else between its setup and the call, one that isn't free, no setup, two setups in one, a setup from before a label.
5. renamed() gives the bytes the compiler writes for the other register, and refuses what it doesn't know.
6. Refused: a callee that returns a struct, is static or drops its `this`, a later argument on the stack, a call among the arguments, two
   functions of one name, a callee with a body in the unit.
7. A callee with a stack argument keeps the parameter as a float. 0x1403A76F0 (r8 of five dropped) is EQUAL that way, 0x140AF9F40 (rdx and
   r9 of five) with the setups after the float moved up. Must fail: small mistakes in the same sources, and a table without the entry.
8. without_floats() on made-up code. Accepted: the one xorps, wherever it stands in the call's block. Refused: none, another register's, one
   whose register something else names before the call, one before a label or in another block.
"""
import os, shutil, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from common import *
import argslots, ltcg, match, regargs, standin

VA, CALLEE = '0x1401F7C30', 0x14074FB60
BASE = open(os.path.join(HERE, 'regargs_tests', 'left_1401F7C30.cpp')).read()
tmp, fails, img = tempfile.mkdtemp(prefix='iblis-regargs-test-'), [], Image(settings()['image'])
CALL = '6, nullptr, FOG_GetReturnAddress(), 0'


def run(text, va=VA):
    p = os.path.join(tmp, 'candidate.cpp')
    open(p, 'w').write(text)
    return match.run_build(va, p, img, False, 'unit')


def edit(new):
    assert BASE.count(CALL) == 2
    return BASE.replace(CALL, new, 1)


def code(*hexes):
    return list(ltcg._md().disasm(bytes.fromhex(''.join(hexes)), 0))


def refusal(f, *a):
    try:
        return None, f(*a)
    except regargs.Refused as e:
        return str(e), None


try:
    res = run(BASE)
    said = ' '.join(res['compared']) if res['status'] == 'EQUAL' else str(res['problems'])
    if res['status'] != 'EQUAL' or [(r['callee'], r['argument'], r.get('left_out')) for r in res['ltcg']] != [(va_key(CALLEE), 2, True)] \
            or 'compiled without 1 dropped register argument' not in said:
        fails.append('1: %s: %s' % (res['status'], said[:600]))
    if set(os.listdir(tmp)) - {'candidate.cpp', 'candidate.obj'}:
        fails.append('1: files left behind: %s' % os.listdir(tmp))

    for what, new in {'another first argument': '7, nullptr, FOG_GetReturnAddress(), 0',
                      'another fourth argument': '6, nullptr, FOG_GetReturnAddress(), 1',
                      'another third argument': '6, nullptr, nullptr, 0',
                      'the first and the third swapped': '(int)(long long)FOG_GetReturnAddress(), nullptr, (const char*)6, 0',
                      'the third and the fourth swapped': '6, nullptr, (const char*)0, (int)(long long)FOG_GetReturnAddress()',
                      'the third in the place of the dropped one': '6, FOG_GetReturnAddress(), nullptr, 0'}.items():
        res = run(edit(new))
        if res['status'] in ('EQUAL', 'INCONSISTENT'):
            fails.append('2: %s: %s' % (what, res['status']))

    real = ltcg.reviewed
    for what, table in (('no entry', {}), ('an entry for the first argument', {CALLEE: {0}}), ('an entry for the third argument', {CALLEE: {2}})):
        regargs.ltcg.reviewed = lambda: table
        res = run(BASE)
        if res['status'] in ('EQUAL', 'INCONSISTENT'):
            fails.append('3: with %s: %s' % (what, res['status']))
    regargs.ltcg.reviewed = real

    CALLS = 'e800000000'
    MOV_EDX_5, LEA_RDX, XOR_R8, MOV_R8_RBX, MOV_ECX_6 = 'ba05000000', '488d542420', '4533c0', '4c8bc3', 'b906000000'
    LEA_ECX_R8, MOV_EAX_EDX, MOV_EAX_R8D, MOV_EAX_R9D, MOV_R9_RBX, NOP = '418d4806', '8bc2', '418bc0', '418bc1', '4c8bcb', '90'
    both = {1: 2, 2: 3}                                      # rdx to r8, r8 to r9: the second of four arguments left out
    for what, move, parts, starts, want in (
            ('in order', both, (MOV_EDX_5, XOR_R8, MOV_ECX_6), (), {0: (8, {}), 1: (9, {})}),
            ('the other way round', both, (XOR_R8, MOV_EDX_5, MOV_ECX_6), (), {0: (9, {}), 1: (8, {})}),
            ('another setup builds on one', both, (XOR_R8, MOV_EDX_5, LEA_ECX_R8), (), {0: (9, {}), 1: (8, {}), 2: (None, {8: 9})}),
            ('the register is read before its setup', both, (MOV_EAX_EDX, MOV_EDX_5, XOR_R8), (), {1: (8, {}), 2: (9, {})}),
            ('one argument, r9 used elsewhere', {1: 2}, (MOV_R9_RBX, LEA_RDX), (), {1: (8, {})}),
            ('the register is read after its setup', both, (MOV_EDX_5, XOR_R8, MOV_EAX_EDX), (), None),
            ('the register it takes is read', {1: 2}, (MOV_EDX_5, MOV_EAX_R8D), (), None),
            ('the register it takes is set', {1: 2}, (MOV_EDX_5, XOR_R8), (), None),
            ('the last register it takes is read', both, (XOR_R8, MOV_EDX_5, MOV_EAX_R9D), (), None),
            ('the old value is read where the new one is now', both, (MOV_EDX_5, MOV_EAX_R8D, XOR_R8), (), None),
            ('no setup', both, (MOV_EDX_5, NOP), (), None),
            ('a setup that reads its own register', {1: 2}, ('488d5208',), (), None),
            ('a label between the setup and the call', {1: 2}, (MOV_EDX_5, NOP), (5,), None),
            ('a call between the setup and the call', {1: 2}, (MOV_EDX_5, CALLS), (), None)):
        insns = code(*parts, CALLS)
        why, got = refusal(regargs.around_call, insns, len(insns) - 1, move, 1 + len(move), set(starts), '+0')
        if got != want:
            fails.append('4: %s: %s %s' % (what, why, got))

    for old, dest, reads, new in (
            ('ba05000000', 8, {}, '41b805000000'), ('41b805000000', 9, {}, '41b905000000'), ('33d2', 8, {}, '4533c0'), ('4533c0', 9, {}, '4533c9'),
            ('4532c0', 9, {}, '4532c9'), ('32d2', 8, {}, '4532c0'), ('b205', 8, {}, '41b005'), ('488d542420', 8, {}, '4c8d442420'),
            ('488bd3', 8, {}, '4c8bc3'), ('488bd0', 8, {}, '4c8bc0'), ('8bd6', 8, {}, '448bc6'), ('488b5308', 8, {}, '4c8b4308'), ('0fb65301', 8, {}, '440fb64301'),
            ('400fb6d6', 8, {}, '440fb6c6'), ('4863d1', 8, {}, '4c63c1'), ('48c7c2ffffffff', 8, {}, '49c7c0ffffffff'), ('418d4806', None, {8: 9}, '418d4906'),
            ('8d5106', 8, {}, '448d4106'), ('8d4a06', None, {2: 8}, '418d4806'), ('488d0c50', None, {2: 8}, '4a8d0c40'), ('488d1500000000', 8, {}, '4c8d0500000000'),
            ('418bd0', 8, {8: 9}, '458bc1'), ('0f57c0', 8, {}, None), ('c7020500 0000'.replace(' ', ''), 8, {}, None), ('480fafd3', 8, {}, None)):
        why, got = refusal(regargs.renamed, code(old)[0], dest, reads)
        if (got.hex() if got else None) != new:
            fails.append('5: %s for %s %s: %s %s' % (old, dest, reads, got and got.hex(), why))

    for name, want in (('?f@@YAXHPEBD0H@Z', 0), ('?f@C@@QEAAPEAU1@PEBDPEAX@Z', 1), ('?f@C@N@@AEBAXH@Z', 1), ('?f@C@@UEAAXH@Z', 1), ('?f@C@@SAXH@Z', 0),
                       ('?f@@YA?AUS@@H@Z', None), ('?f@C@@QEAA?AVS@@H@Z', None), ('?f@C@@QEBA?BUS@@H@Z', None), ('f', None), ('??0C@@QEAA@H@Z', None)):
        if refusal(regargs.lists, name)[1] != want:
            fails.append('6: the arguments of %s: %s' % (name, refusal(regargs.lists, name)))
    left_as_it_is = 'without the dropped register arguments: not tried'
    for what, old, new in (
            ('a call in the place of the dropped argument', CALL, '6, FOG_GetReturnAddress(), FOG_GetReturnAddress(), 0'),
            ('a body in the unit', 'struct Item_1401F7C30', 'inline void FOG_DisplayHalt(int n, const char* a, const char* b, int c) { if (n) exit(n); }\nstruct Item_1401F7C30'),
            ('two functions of the name', 'struct Item_1401F7C30', 'void FOG_DisplayHalt(int, const char*, const char*, int, int);\nstruct Item_1401F7C30')):
        res = run(BASE.replace(old, new, 1))
        if res['status'] in ('EQUAL', 'INCONSISTENT') or left_as_it_is not in str(res['problems']):
            fails.append('6: %s: %s %s' % (what, res['status'], str(res['problems'])[:400]))

    real = ltcg.reviewed
    for va, call, count, how, wrong in (
            ('0x1403A76F0', 'MISSMODE_AddDamageValue(pGame, pMissile, nullptr, pDamage, nBonus);', 1, 'kept in their registers: ', {
                'the first two swapped': 'MISSMODE_AddDamageValue((D2GameStrc*)pMissile, (D2UnitStrc*)pGame, nullptr, pDamage, nBonus);',
                'another stack argument': 'MISSMODE_AddDamageValue(pGame, pMissile, nullptr, pDamage, nBonus + 1);',
                'another fourth argument': 'MISSMODE_AddDamageValue(pGame, pMissile, nullptr, (D2DamageStrc*)pMissile, nBonus);'}),
            ('0x140AF9F40', 'sub_0000000140AEF300(pMetrics, nullptr, szName, nullptr, 1.0f);', 2, 'the setups after the float one place further up: ', {
                'another first argument': 'sub_0000000140AEF300(nullptr, nullptr, szName, nullptr, 1.0f);',
                'the first in the place of the third': 'sub_0000000140AEF300(pMetrics, nullptr, (const char*)pMetrics, nullptr, 1.0f);',
                'another stack argument': 'sub_0000000140AEF300(pMetrics, nullptr, szName, nullptr, 2.0f);'})):
        text = open(os.path.join(HERE, 'regargs_tests', 'float_%s.cpp' % va[2:])).read()
        assert text.count(call) == 1
        argslots.ENABLED = False                             # the simpler rule explains 0x140AF9F40 too, and is tried first
        res = run(text, va)
        argslots.ENABLED = True
        if res['status'] not in ('EQUAL', 'INCONSISTENT') or how not in ' '.join(res['compared']) or 'compiled without %d dropped' % count not in ' '.join(res['compared']):
            fails.append('7: %s: %s: %s %s' % (va, res['status'], ' '.join(res['compared'])[-600:], str(res['problems'])[:600]))
        for what, new in wrong.items():
            res = run(text.replace(call, new), va)
            if res['status'] in ('EQUAL', 'INCONSISTENT'):
                fails.append('7: %s: %s: %s' % (va, what, res['status']))
        regargs.ltcg.reviewed = lambda: {}
        res = run(text, va)
        regargs.ltcg.reviewed = real
        if res['status'] in ('EQUAL', 'INCONSISTENT'):
            fails.append('7: %s: with no entry: %s' % (va, res['status']))

    class Made:                                              # an object with one function, which calls one callee
        def __init__(self, text):
            self.sections = [dict(name='.text', data=text, relocs=[(len(text) - 4, 1, 'REL32')])]
            self.symbols = {0: dict(idx=0, name='f', value=0, sec=1, type=0x20, cls=2), 1: dict(idx=1, name='g', value=0, sec=0, type=0x20, cls=2)}
            self.lines = {}
    FLOAT, FLOAT1, USE2, STORE2, JUMP = '0f57d2', '0f57c9', '0f28da', '0f28d3', '7500'
    for what, parts, want in (
            ('right before the call', (MOV_ECX_6, FLOAT), MOV_ECX_6), ('first of the setups', (FLOAT, MOV_ECX_6, MOV_EDX_5), MOV_ECX_6 + MOV_EDX_5),
            ('one in an earlier block', (FLOAT, JUMP, NOP), None), ('none', (MOV_ECX_6,), None), ("another register's", (FLOAT1, MOV_ECX_6), None),
            ('the register is read before the call', (FLOAT, USE2, MOV_ECX_6), None), ('the register is set before the call', (FLOAT, STORE2), None),
            ('a label between it and the call', ('eb00', FLOAT.replace(FLOAT, NOP), FLOAT, 'ebfc'), None)):
        made = Made(bytes.fromhex(''.join(parts) + CALLS))
        why, got = refusal(regargs.without_floats, made, made.symbols[0], lambda s: 5, 5, [2])
        got = got and got[0].sections[0]['data'].hex()
        if got != (want and want + CALLS):
            fails.append('8: %s: %s %s' % (what, why, got))
finally:
    shutil.rmtree(tmp, ignore_errors=True)
if fails:
    print('\n'.join('FAIL ' + f for f in fails))
    sys.exit(1)
print('ok: a dropped register argument can be left out of a call with the right source only, and only its own setups change')
