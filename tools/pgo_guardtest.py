#!/usr/bin/env python3
"""Checks for pgo.normalise on a static's guard whose compare and branch have movs between them. Run after changing it.

1. Must pass: `cmp [$TSS], eax ; jg INIT` with 0 to 3 movs in between comes out as `cmp ; the same movs in the same
   order ; jle REST ; initialiser ; REST`, byte for byte.
2. Must fail: four movs, or anything that isn't a mov (an instruction that writes the flags, a lea, a call), leaves
   the function alone: normalise returns no object.
3. Must fail: the branch isn't a jg.
4. With thread=True, `jg INIT ; jmp L ; C:` whose INIT returns to C comes out as `jle L ; INIT ; C:`; without it, or when
   something else jumps to the `jmp L`, it doesn't.
5. With regs, the guard read takes the original's registers; refused when one of them holds something the code still
   reads, when the read between them uses one, and when a register isn't a volatile one.
6. With rule=True, every loop head is padded as tools/ltcg.py's _pad_bytes says.
7. The moved initialiser's unwind entry goes when the entry around it restores the same registers through another number of
   chain links, or lists the same saves in another order; it stays when the register or its slot differs, when a save is missing,
   when a register is in the list twice in another order, and when an entry other than the function's own has a handler.
   An initialiser that lands where another entry begins loses its entry, and the other entry stays; neither goes when it isn't known
   which of the two is the initialiser's.
8. The read of _tls_index is folded when the slot read that uses it stands at most eight instructions behind it, with nothing in
   between that touches the register; otherwise the function is left alone. A jump to the folded read goes to what stood behind it.
"""
import os, struct, sys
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


def unit(body, rel, names):
    """An object with one function `f` = body; rel: [(offset, name, kind)]."""
    u = Unit(b'')
    order = ['f'] + names
    u.symbols = {k: dict(name=n, idx=k, type=0x20 if n in ('f',) or n.startswith('_Init') else 0, cls=2, sec=1 if n == 'f' else 0, value=0)
                 for k, n in enumerate(order)}
    u.sections = [dict(name='.text$mn', data=body, relocs=[(o, order.index(n), k) for o, n, k in rel], characteristics=0, flags=0)]
    return u


TSS, HDR, FTR = '?$TSS0@f', '_Init_thread_header', '_Init_thread_footer'


def hop_unit(entry=b''):
    """entry ; cmp ; jg INIT ; jmp L ; C: mov rax, rbx ; ret ; L: xor eax, eax ; ret ; INIT ; jmp C"""
    c, l = b'\x48\x8b\xc3\xc3', b'\x33\xc0\xc3'
    head = len(entry) + 6
    jg = bytes([0x7F, 2 + len(c) + len(l)])
    jmp = bytes([0xEB, len(c)])
    i = head + 2 + 2 + len(c) + len(l)
    body = entry + CMP + jg + jmp + c + l + INIT + bytes([0xEB, (head + 4 - (i + len(INIT) + 2)) & 0xFF])
    n = len(entry)
    return unit(body, [(n + 2, TSS, 'REL32'), (i + 3, TSS, 'REL32'), (i + 8, HDR, 'REL32'), (i + 15, TSS, 'REL32'), (i + 20, FTR, 'REL32')], [TSS, HDR, FTR])


def code(u, **kw):
    new, notes = pgo.normalise(u, u.symbols[0], **kw)
    return new and bytes(new.sections[0]['data'])


want = CMP + bytes([0x7E, len(INIT) + 4]) + INIT + b'\x48\x8b\xc3\xc3' + b'\x33\xc0\xc3'
if code(hop_unit(), thread=True) != want:
    fails.append('4: the hop: %s, expected %s' % (code(hop_unit(), thread=True), want.hex()))
if code(hop_unit()) == want:
    fails.append('4: the hop was taken without thread=True')
other = b'\x85\xc9\x74\x08'          # test ecx, ecx ; je <the jmp L>
if code(hop_unit(other), thread=True) == other + want:
    fails.append('4: a jmp something else leads to was dropped')

GS = b'\x65\x48\x8b\x04\x25\x58\0\0\0'      # mov rax, gs:[58h]


def read_unit(tail=b'\x33\xc0\xc3', between=b''):
    """mov rax, gs:[58h] ; mov edx, [_tls_index] ; mov r8d, SECREL ; mov rcx, [rax+rdx*8] ; between ; mov eax, [r8+rcx] ;
    cmp [$TSS], eax ; jg INIT ; tail ; INIT ; jmp tail"""
    b = GS + b'\x8b\x15\0\0\0\0' + b'\x41\xb8\0\0\0\0' + b'\x48\x8b\x0c\xd0' + between + b'\x41\x8b\x04\x08'
    n = len(b)
    b += CMP + bytes([0x7F, len(tail)]) + tail
    i = len(b)
    b += INIT + bytes([0xEB, (n + 8 - (i + len(INIT) + 2)) & 0xFF])
    return unit(b, [(11, '_tls_index', 'REL32'), (17, '_Init_thread_epoch', 'SECREL'), (n + 2, TSS, 'REL32'), (i + 3, TSS, 'REL32'),
                    (i + 8, HDR, 'REL32'), (i + 15, TSS, 'REL32'), (i + 20, FTR, 'REL32')], ['_tls_index', '_Init_thread_epoch', TSS, HDR, FTR])


# offset in edx, slot in rcx, value in r9d
want = GS + b'\xba\0\0\0\0' + b'\x48\x8b\x08' + b'\x44\x8b\x0c\x0a' + b'\x44\x39\x0d\0\0\0\0' + bytes([0x7E, len(INIT)]) + INIT + b'\x33\xc0\xc3'
u = read_unit()
new, _ = pgo.normalise(u, u.symbols[0], regs=[(2, 1, 9)])
if bytes(new.sections[0]['data']) != want:
    fails.append('5: the registers: %s, expected %s' % (bytes(new.sections[0]['data']).hex(), want.hex()))
elif sorted(o for o, _i, _k in new.sections[0]['relocs'])[:2] != [10, 24]:
    fails.append('5: the relocations did not follow: %s' % sorted(new.sections[0]['relocs']))
for name, kw, regs in (('a value read after it', dict(tail=b'\x41\x8b\xc1\xc3'), (2, 1, 9)),             # mov eax, r9d ; ret
                       ('an argument a call may take', dict(tail=b'\xff\xd0\xc3'), (2, 1, 9)),           # call rax ; ret
                       ('a register used in between', dict(between=b'\x49\x8b\xd9'), (2, 1, 9)),        # mov rbx, r9
                       ('a register the function must keep', {}, (3, 1, 0)), ('one register twice', {}, (2, 2, 0))):
    u = read_unit(**kw)
    new, notes = pgo.normalise(u, u.symbols[0], regs=[regs])
    if any('registers of the original' in n for n in notes):
        fails.append('5: %s: taken' % name)
if pgo.image_guards(want) != [(2, 1, 9)]:
    fails.append('5: image_guards: %s' % pgo.image_guards(want))

import ltcg
for lead in range(0, 16):
    # n nops' worth of code before a loop: cmp ; jg INIT ; <lead one-byte pushes> ; HEAD: dec ecx ; jne HEAD ; ret
    tail = b'\x53' * lead + b'\xff\xc9\x75\xfc\xc3'
    b = CMP + bytes([0x7F, len(tail)]) + tail
    i = len(b)
    b += INIT + bytes([0xEB, (8 - (i + len(INIT) + 2)) & 0xFF])
    u = unit(b, [(2, TSS, 'REL32'), (i + 3, TSS, 'REL32'), (i + 8, HDR, 'REL32'), (i + 15, TSS, 'REL32'), (i + 20, FTR, 'REL32')], [TSS, HDR, FTR])
    at = 8 + len(INIT) + lead
    pad = ltcg._pad_bytes(at, 16, 4)
    want = CMP + bytes([0x7E, len(INIT)]) + INIT + b'\x53' * lead + pgo._nops(pad) + b'\xff\xc9\x75\xfc\xc3'
    if code(u, rule=True) != want:
        fails.append('6: a loop head at %d: %s, expected %s' % (at % 16, (code(u, rule=True) or b'').hex(), want.hex()))


def merged(inner, outer, handler=False, root=False, start=0x20, own=(), kept={0, 1}):
    """Does _merge_unwind drop the entry at +0x20..+0x30, which lies inside the one at +0x10..+0x40? inner, outer: its chain,
    each link a list of unwind codes (2 bytes op/info, 2 bytes operand), ending at the function's own entry (sub rsp, 20h), which
    has a handler when `root` is set."""
    xdata, xrel, at = bytearray(bytes([0x19 if root else 0x01]) + b'\x04\x01\x00\x04\x32\x00\x00'), [], {}
    def link(chain):
        """The offset of the info for chain[0], its parents laid out first."""
        up = link(chain[1:]) if len(chain) > 1 else 0
        a = len(xdata)
        codes = b''.join(bytes([5, op]) + struct.pack('<H', slot) for op, slot in chain[0])
        xdata.extend(bytes([0x09 if handler else 0x21, 5 if codes else 0, len(codes) // 2, 0]) + codes)
        p = len(xdata)
        xdata.extend(struct.pack('<III', 0, 0x10, up))
        xrel.extend([(p, 0, 'ADDR32NB'), (p + 4, 0, 'ADDR32NB'), (p + 8, 1, 'ADDR32NB')])
        return a
    pdata = b''.join(struct.pack('<III', b, e, u) for b, e, u in ((0, 0x10, 0), (0x10, 0x40, link(outer)), (start, 0x30, link(inner))))
    prel = [(o + d, k, 'ADDR32NB') for o in (0, 12, 24) for d, k in ((0, 0), (4, 0), (8, 1))]
    u = Unit(b'')
    u.symbols = {0: dict(name='f', idx=0, type=0x20, cls=2, sec=1, value=0), 1: dict(name='$unwind$f', idx=1, type=0, cls=3, sec=3, value=0)}
    u.sections = [dict(name='.text$mn', data=b'\x90' * 0x40, relocs=[], characteristics=0, flags=0),
                  dict(name='.pdata', data=pdata, relocs=prel, characteristics=0, flags=0),
                  dict(name='.xdata', data=bytes(xdata), relocs=xrel, characteristics=0, flags=0)]
    pgo._merge_unwind(u, u.symbols[0], [], {start}, own)
    left = {r[0] // 12 for r in u.sections[1]['relocs']}
    return left == kept


RBX, RBX2, RSI = (0x34, 11), (0x34, 12), (0x64, 11)       # mov [rsp+58h], rbx ; mov [rsp+60h], rbx ; mov [rsp+58h], rsi
for name, inner, outer, kw, want in (
        ('the same save, one link more', [[], [RBX]], [[RBX]], {}, True),
        ('the same save, two links more', [[], [], [RBX]], [[RBX]], {}, True),
        ('the same two saves, cut elsewhere', [[RSI], [RBX]], [[RSI, RBX]], {}, True),
        ('the same two saves in another order', [[RSI, RBX]], [[RBX, RSI]], {}, True),
        ('another order, one register twice', [[RBX, RBX2]], [[RBX2, RBX]], {}, False),
        ('another order, another slot', [[RSI, RBX]], [[RBX2, RSI]], {}, False),
        ('the function\'s own entry has a handler', [[RSI, RBX]], [[RBX, RSI]], dict(root=True), True),
        ('written the same', [[RBX]], [[RBX]], {}, True),
        ('another slot', [[], [RBX2]], [[RBX]], {}, False),
        ('another register', [[], [RSI]], [[RBX]], {}, False),
        ('a save too few', [[], []], [[RBX]], {}, False),
        ('a save too many', [[RSI], [RBX]], [[RBX]], {}, False),
        ('the same start as the entry around it', [[], [RBX]], [[RBX]], dict(start=0x10, own={(1, 24)}), True),
        ('the same start, the initialiser unknown', [[], [RBX]], [[RBX]], dict(start=0x10, kept={0, 1, 2}), True),
        ('the same start, both an initialiser\'s', [[], [RBX]], [[RBX]], dict(start=0x10, own={(1, 12), (1, 24)}, kept={0, 1, 2}), True),
        ('the same start, another slot', [[], [RBX2]], [[RBX]], dict(start=0x10, own={(1, 24)}, kept={0, 1, 2}), True),
        ('a handler', [[], [RBX]], [[RBX]], dict(handler=True), False)):
    if merged(inner, outer, **kw) != want:
        fails.append('7: %s: %s' % (name, 'kept' if want else 'dropped'))


def tls(between):
    """Is the index folded in: mov ecx, [_tls_index] ; between ; mov rax, gs:[58h] ; mov rcx, [rax+rcx*8] ; mov eax, [rcx] ; ret?"""
    u = Unit(b'')
    u.symbols[4] = dict(name='_tls_index', idx=4, type=0, cls=2, sec=0, value=0)
    body = b'\x8b\x0d\0\0\0\0' + between + b'\x65\x48\x8b\x04\x25\x58\0\0\0' + b'\x48\x8b\x0c\xc8' + b'\x8b\x01\xc3'
    u.sections[0].update(data=body, relocs=[(2, 4, 4)])
    return any('_tls_index' in n for n in pgo.normalise(u, u.symbols[0])[1])


MOV_EDI = b'\x8b\xfa'                      # mov edi, edx
for name, between, want in [('%d instructions' % n, MOV_EDI * n, n <= 6) for n in range(9)] + [
        ('a read of the index', MOV_EDI * 5 + b'\x8b\xf9', False), ('a write of the index', b'\x8b\xca' + MOV_EDI * 5, False)]:
    if tls(between) != want:
        fails.append('8: %s between the index and gs: %s' % (name, 'kept' if want else 'folded'))
u = Unit(b'')
u.symbols[4] = dict(name='_tls_index', idx=4, type=0, cls=2, sec=0, value=0)
u.sections[0].update(data=b'\x74\x02' + MOV_EDI + b'\x8b\x0d\0\0\0\0' + MOV_EDI + b'\x48\x8b\x0c\xc8\x8b\x01\xc3', relocs=[(6, 4, 4)])
new = pgo.normalise(u, u.symbols[0])[0]
if not new or bytes(new.sections[0]['data']) != b'\x74\x02' + MOV_EDI * 2 + b'\x48\x8b\x08\x8b\x01\xc3':
    fails.append('8: a jump to the folded index read: %s' % (new and bytes(new.sections[0]['data']).hex()))
if fails:
    print('\n'.join('FAIL ' + f for f in fails))
    sys.exit(1)
print('ok: movs before the branch, the jump behind a guard, the guard read\'s registers, the loop heads, the unwind entries and the index read')
