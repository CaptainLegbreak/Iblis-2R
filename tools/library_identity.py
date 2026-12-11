#!/usr/bin/env python3
"""Find the image's statically linked Microsoft runtime by identity and write build/library_functions.json.

  library_identity.py [--lib PATH ...]     default: libcmt, libvcruntime, libcpmt, libconcrt from the toolset in
                                           your settings, and libucrt from the Windows SDK next to it

Every function in every object of those libraries is compared with the image's functions of the same length, the
bytes its relocations fill in masked out. A match of 24 bytes or more counts; a shorter one counts only when it is
the only function in the image with those bytes and it sits between two longer runtime matches (the linker keeps a
library's objects together). These functions are library code, like the third-party middleware: never claimed,
grey on the grid, named after the runtime symbol. The file holds addresses, lengths and symbol names only.
"""
import argparse, bisect, collections, glob, json, os, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import *

ap = argparse.ArgumentParser()
ap.add_argument('--lib', action='append', help='a .lib to search (repeatable); default: the runtime next to your cl.exe')
ap.add_argument('--min', type=int, default=24, help='length from which a single match is accepted (default 24)')
a = ap.parse_args()
s = settings()
img = Image(s['image'])


def default_libs():
    tools_dir = os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(s['cl']))))   # .../MSVC/14.28.x
    libs = [os.path.join(tools_dir, 'lib', 'x64', n) for n in ('libcmt.lib', 'libvcruntime.lib', 'libcpmt.lib', 'libconcrt.lib')]
    root = os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(tools_dir))))     # above VC/
    for kits in (os.path.join(root, 'Windows Kits', '10', 'Lib'), r'C:\Program Files (x86)\Windows Kits\10\Lib'):
        libs += sorted(glob.glob(os.path.join(kits, '*', 'ucrt', 'x64', 'libucrt.lib')))[-1:]
    return [l for l in libs if os.path.exists(l)]


def members(path):
    """(member name, bytes) for every COFF object in an archive."""
    d = open(path, 'rb').read()
    if d[:8] != b'!<arch>\n':
        die('%s is not a .lib archive' % path)
    o, longnames = 8, b''
    while o + 60 <= len(d):
        name = d[o:o + 16].decode('latin1').strip()
        size = int(d[o + 48:o + 58].decode().strip())
        body = d[o + 60:o + 60 + size]
        if name == '//':
            longnames = body
        elif name not in ('/', ''):
            if name.startswith('/') and name[1:].isdigit():
                k = int(name[1:])
                name = longnames[k:longnames.index(b'\0', k) if b'\0' in longnames[k:] else len(longnames)].decode('latin1')
            yield name.rstrip('/'), body
        o += 60 + size + (size & 1)


def lib_functions(path):
    for mname, body in members(path):
        if body[:4] == b'\0\0\xff\xff' and not (len(body) > 4 and body[4:6] == b'\x02\x00'):
            continue   # import descriptor or LTCG object
        try:
            obj = Obj(body)
        except Exception:
            continue
        for sym in obj.functions():
            sec = obj.sections[sym['sec'] - 1]
            later = [t['value'] for t in obj.symbols.values()
                     if t['sec'] == sym['sec'] and t['type'] == 0x20 and t['value'] > sym['value']]
            end = min(later) if later else len(sec['data'])
            code = sec['data'][sym['value']:end]
            mask = set()
            for off, idx, kind in sec['relocs']:
                if sym['value'] <= off < end:
                    mask.update(range(off - sym['value'], off - sym['value'] + REL_SIZE.get(kind, 4)))
            if code:
                yield dict(lib=os.path.basename(path), obj=mname.split('\\')[-1], symbol=sym['name'], code=code, mask=mask)


funcs = sorted((int(va, 16) - BASE, f['size']) for va, f in functions().items())
by_size = collections.defaultdict(list)
for rva, size in funcs:
    by_size[size].append(rva)
libs = a.lib or default_libs()
if not libs:
    die('no runtime libraries found next to %s; pass --lib' % s['cl'])

found = {}        # rva -> record (unique, long enough)
weak_d = {}       # shorter unique matches, decided by their neighbours
seen = 0
for path in libs:
    n0 = len(found)
    for f in lib_functions(path):
        seen += 1
        code, mask, L = f['code'], f['mask'], len(f['code'])
        hits = []
        for rva in by_size.get(L, ()):
            orig = img.read(rva, L)
            if all(code[i] == orig[i] for i in range(L) if i not in mask):
                hits.append(rva)
        if not hits:
            continue
        rec = dict(lib=f['lib'], obj=f['obj'], symbol=f['symbol'], length=L)
        # a runtime function is linked into the image once: several hits mean the shape is generic (a static
        # initializer, a deleting destructor), not this function
        if len(hits) != 1 or L - len(mask) < (16 if L >= a.min else 8):
            continue
        (found if L >= a.min else weak_d)[hits[0]] = rec
    print('%-18s %6d functions in the image' % (os.path.basename(path), len(found) - n0))

# the linker keeps a library's objects together: keep a match only if a neighbouring function is runtime code too,
# unless it is long enough (64 bytes) to stand on its own; short matches need both neighbours
starts = [r for r, _ in funcs]
idx = {r: i for i, r in enumerate(starts)}


def neighbours(rva, pool):
    i = idx.get(rva)
    return [i > 0 and starts[i - 1] in pool, i is not None and i + 1 < len(starts) and starts[i + 1] in pool]


cand = dict(found)
found = {r: rec for r, rec in cand.items() if rec['length'] >= 64 or any(neighbours(r, cand))}
dropped = len(cand) - len(found)
kept = 0
for rva, rec in weak_d.items():
    if rva not in found and all(neighbours(rva, found)):
        found[rva] = rec
        kept += 1
print('isolated matches dropped: %d; short matches kept between runtime neighbours: %d of %d' % (dropped, kept, len(weak_d)))

out = dict(image=CFG['image']['sha256'], libraries=[os.path.basename(l) for l in libs], library_functions_compared=seen,
           functions=[dict(va=va_key(r), **rec) for r, rec in sorted(found.items())])
json.dump(out, open(os.path.join(ROOT, 'build', 'library_functions.json'), 'w'), indent=1)
total = sum(r['length'] for r in found.values())
print('identified %d runtime functions (%s bytes) -> build/library_functions.json' % (len(found), format(total, ',')))
