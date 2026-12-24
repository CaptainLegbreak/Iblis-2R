#!/usr/bin/env python3
"""Prints the Debug build's version of a function: nothing inlined, every variable in its own stack slot, every assert with its text.

  debugdis.py <VA>                 the function paired with this image's <VA> (build/debug91923.json "at")
  debugdis.py --at <Debug VA>      any function of the Debug program, for a callee the first one shows
  --image PATH                     the Debug program (default ~/image/d2r91923-debug.exe; contrib/CLOUD_LANE.md says where it is)

Read it to see which helpers LTCG inlined and what they are called; its registers and layout say nothing about this image's code.
A pairing is right about nine times in ten: check a constant or a call before you trust it. Its output is disassembly: never commit it."""
import argparse, os, re, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import *
import capstone

ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
ap.add_argument('va', nargs='?')
ap.add_argument('--at')
ap.add_argument('--image', default='~/image/d2r91923-debug.exe')
a = ap.parse_args()
path = os.path.expanduser(a.image)
if not os.path.exists(path):
    die('no Debug program at %s (contrib/CLOUD_LANE.md, "The Debug program")' % path)
D = json.load(open(os.path.join(ROOT, 'build', 'debug91923.json')))['debug']
if a.at:
    at = int(a.at, 16)
elif a.va:
    e = D.get(va_key(a.va)) or die('%s has no pair in the Debug program' % a.va)
    at = int(e['at'], 16)
else:
    ap.error('a VA, or --at')
data = open(path, 'rb').read()
pe = struct.unpack_from('<I', data, 0x3C)[0]
n, opt = struct.unpack_from('<H', data, pe + 6)[0], struct.unpack_from('<H', data, pe + 20)[0]
base = struct.unpack_from('<Q', data, pe + 24 + 24)[0]
secs = [struct.unpack_from('<IIII', data, pe + 24 + opt + 40 * i + 8) for i in range(n)]     # virtual size, address, raw size, raw


def read(rva, size):
    for vs, v, rs, r in secs:
        if v <= rva < v + max(vs, rs):
            return data[r + rva - v:r + min(rva - v + size, rs)]
    return b''


def text(rva):
    b = read(rva, 200).split(b'\0')[0]
    return b.decode('latin1') if len(b) > 3 and all(31 < c < 127 for c in b) else None


def thunk(rva):
    b = read(rva, 5)
    return rva + 5 + struct.unpack('<i', b[1:])[0] if len(b) == 5 and b[0] == 0xE9 else rva


names = {}
for r in functions().values():
    e = D.get(va_key(r['va'])) if 'va' in r else None
    if e:
        names[int(e['at'], 16) - base] = '%s = %s' % (r.get('name', ''), short(r['va']))
dir_ = struct.unpack_from('<II', data, pe + 24 + 112 + 8 * 3)
table = read(*dir_)
rva = thunk(at - base)
ends = [struct.unpack_from('<II', table, i) for i in range(0, len(table) - 11, 12)]
end = next((q for p, q in ends if p == rva), None) or die('0x%X starts no function of the Debug program' % (rva + base))
e = next((e for e in D.values() if int(e['at'], 16) == rva + base), {})
size = dict((p, q - p) for p, q in ends)


def record(t):
    """The text of the assert whose static record (file, line, message, title, expression) is at t, or None."""
    q = read(t, 40)
    if len(q) == 40:
        f, l, _, _, ex = struct.unpack('<5Q', q)
        if 0 < l < 100000 and base < f < base + (1 << 28) and base < ex < base + (1 << 28) and text(ex - base):
            return 'assert, line %d: %s' % (l, text(ex - base))


def assert_of(t):
    """The assert a small function raises: each one is a lambda of its own here."""
    b = read(t, size.get(t, 0)) if size.get(t, 999) < 200 else b''
    for m in re.finditer(rb'[\x48\x4c]\x8d[\x05\x0d\x15\x1d\x25\x2d\x35\x3d]', b):
        r = record(t + m.start() + 7 + struct.unpack_from('<i', b + bytes(4), m.start() + 3)[0])
        if r:
            return r


try:
    print('Debug 0x%X, %d bytes  %s  %s' % (rva + base, end - rva, e.get('name', ''), e.get('file', '')))
    for x in capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64).disasm(read(rva, end - rva), rva + base):
        note, m = '', re.search(r'rip ([+-]) (0x[0-9a-f]+)', x.op_str)
        if x.mnemonic == 'call' and x.op_str.startswith('0x'):
            t = thunk(int(x.op_str, 16) - base)
            note = assert_of(t) or '-> 0x%X %s' % (t + base, names.get(t, ''))
        elif m:
            t = x.address + x.size + int(m.group(2), 16) * (1 if m.group(1) == '+' else -1) - base
            s = text(t)
            note = '"%s"' % s if s else record(t) or '[0x%X]' % (t + base)
        print('  %X  %-8s %-44s %s' % (x.address, x.mnemonic, x.op_str, note))
except BrokenPipeError:
    sys.stderr.close()
