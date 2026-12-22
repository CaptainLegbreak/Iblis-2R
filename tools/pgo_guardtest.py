#!/usr/bin/env python3
"""Checks for pgo.normalise on a static's guard whose compare and branch have movs between them. Run after changing it.

1. Must pass: `cmp [$TSS], eax ; jg INIT` with 0 to 3 movs in between comes out as `cmp ; the same movs in the same
   order ; jle REST ; initialiser ; REST`, byte for byte.
2. Must fail: four movs, or anything that isn't a mov (an instruction that writes the flags, a lea, a call), leaves
   the function alone: normalise returns no object.
3. Must fail: the branch isn't a jg.
"""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import pgo

CMP, LEA, CALL = b'\x39\x05\0\0\0\0', b'\x48\x8d\x0d\0\0\0\0', b'\xe8\0\0\0\0'     # cmp [rip], eax ; lea rcx, [rip] ; call
MOVS = [b'\x48\x8b\x19', b'\x48\x89\x4c\x24\x08', b'\x8b\xfa', b'\x4c\x8b\xc1']  # mov rbx, [rcx] ; mov [rsp+8], rcx ; mov edi, edx ; mov r8, rcx
INIT = LEA + CALL + LEA + CALL              # _Init_thread_header, _Init_thread_footer
REST = b'\x48\x8b\xc3\xc3'                  # mov rax, rbx ; ret


class Unit:
    """An object with one function: cmp ; between ; jcc INIT ; REST ; INIT ; jmp REST."""
    def __init__(self, between, cc=0xF):
        head = CMP + between
        body = head + bytes([0x70 + cc, len(REST)]) + REST + INIT + bytes([0xEB, (-(len(REST) + len(INIT) + 2)) & 0xFF])
        i = len(head) + 2 + len(REST)
        rel = [(2, 1), (i + 3, 1), (i + 8, 2), (i + 15, 1), (i + 20, 3)]
        self.symbols = {k: dict(name=n, idx=k, type=t, cls=2, sec=s, value=0)
                        for k, n, t, s in ((0, 'f', 0x20, 1), (1, '?$TSS0@f', 0, 0), (2, '_Init_thread_header', 0x20, 0), (3, '_Init_thread_footer', 0x20, 0))}
        self.sections = [dict(name='.text$mn', data=body, relocs=[(o, k, 4) for o, k in rel], characteristics=0, flags=0)]


def run(between, cc=0xF):
    unit = Unit(between, cc)
    new, notes = pgo.normalise(unit, unit.symbols[0])
    return new and bytes(new.sections[0]['data'])


fails = []
for n in range(4):
    movs = b''.join(MOVS[:n])
    want = CMP + movs + bytes([0x7E, len(INIT)]) + INIT + REST
    got = run(movs)
    if got != want:
        fails.append('1: %d movs: %s, expected %s' % (n, got and got.hex(), want.hex()))
bad = dict(four_movs=b''.join(MOVS), add=b'\x48\x83\xc3\x01', inc=b'\xff\xc3', xor=b'\x33\xc0', lea=b'\x48\x8d\x59\x08', call=b'\xff\xd2',
           mov_then_add=MOVS[0] + b'\x48\x83\xc3\x01', test=b'\x85\xc0')
for name, between in bad.items():
    if run(between) is not None:
        fails.append('2: %s was accepted between the compare and the branch' % name)
for cc in (0xE, 0xC, 0x5, 0x7):
    if run(MOVS[0], cc) is not None:
        fails.append('3: condition %#x was taken for a guard' % cc)
if fails:
    print('\n'.join('FAIL ' + f for f in fails))
    sys.exit(1)
print('ok: up to three movs are stepped over and stay in place; nothing else is')
