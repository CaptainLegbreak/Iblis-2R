#!/usr/bin/env python3
"""List open functions that save a callee-saved register and never use it: python3 contrib/deadsaves.py [max size] [--tried|--new]

Such a save is the trace of an inlined member function or constructor: its `this` (the address of a member at a non-zero
offset) lived across a call and got a register, and later its uses were folded into the outer object's address. See
"A saved register nobody uses" in docs/MATCHING_LESSONS.md for the source shape that gives it back.

Prints size, address, the unused register and whether the function was attempted before. Reads only; claims nothing.
"""
import json, os, re, struct, sys
R = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); sys.path.insert(0, R + '/tools'); os.chdir(R)
import capstone
from common import settings
args = [a for a in sys.argv[1:] if not a.startswith('--')]
limit = int(args[0]) if args else 700
image = open(settings()['image'], 'rb').read()
pe = struct.unpack_from('<I', image, 0x3c)[0]
count, optional = struct.unpack_from('<H', image, pe + 6)[0], struct.unpack_from('<H', image, pe + 20)[0]
sections = [struct.unpack_from('<IIII', image, pe + 24 + optional + 40 * i + 8) for i in range(count)]
def offset(rva):
    return next(raw + rva - start for size, start, _, raw in sections if start <= rva < start + size)
names = {'rbx': 'rbx ebx bx bl bh', 'rbp': 'rbp ebp bp bpl', 'rsi': 'rsi esi si sil', 'rdi': 'rdi edi di dil'}
names.update({'r%d' % n: 'r%d r%dd r%dw r%db' % (n, n, n, n) for n in range(12, 16)})
uses = {k: re.compile(r'\b(' + '|'.join(v.split()) + r')\b') for k, v in names.items()}
def folder(name): return set(os.listdir('queue/' + name)) if os.path.isdir('queue/' + name) else set()
closed, tried = folder('submitted') | folder('matched') | folder('claimed'), folder('attempted')
decoder = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
rows = []
for entry in json.load(open('build/functions.json'))['functions']:
    va, size = int(entry[0], 16), entry[1]
    name = '%X' % va
    if name in closed or not 20 <= size <= limit: continue
    code = [(i.mnemonic, i.op_str) for i in decoder.disasm(image[offset(va - 0x140000000):][:size], 0)]
    for reg in names:
        saves = [k for k, (m, s) in enumerate(code) if (m == 'push' and s == reg) or (m == 'mov' and re.fullmatch(r'qword ptr \[r(sp|11|ax)[^\]]*\], ' + reg, s))]
        loads = [k for k, (m, s) in enumerate(code) if (m == 'pop' and s == reg) or (m == 'mov' and re.fullmatch(reg + r', qword ptr \[r(sp|11)[^\]]*\]', s))]
        if saves and loads and not any(uses[reg].search(s) for k, (m, s) in enumerate(code) if k not in saves and k not in loads):
            rows.append((size, name, reg, 'tried' if name in tried else 'new')); break
for size, name, reg, state in sorted(rows):
    if ('--tried' in sys.argv and state != 'tried') or ('--new' in sys.argv and state != 'new'): continue
    print(size, name, reg, state)
