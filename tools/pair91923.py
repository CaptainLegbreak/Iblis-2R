#!/usr/bin/env python3
"""Pairs this build with the unprotected Release build 91923 (patch 3.1.1) and takes what this image doesn't have from it.

  pair91923.py IMAGE91923 [--write]

91923's Release D2R.exe was made by the same compiler with link-time code generation, has its whole import table and its variables'
start values. Two functions pair when their code is equal once addresses are masked: first code only one function in each build has,
then what paired functions call at the same place, and their neighbours in address order. Addresses equal code uses at the same place pair too.
--write updates build/imports.json (the function behind each import slot; a name the pairing contradicts is reported and replaced) and
build/start_values.json (numbers and flags only, never tables or strings). The image itself is game code and never goes into the repository."""
import collections, hashlib, json, os, pickle, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import *
import capstone, pefile
import datadefs, start_values

MIN_BYTES = 24          # shorter code is equal by chance
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
md.detail = True


def functions_of(path):
    """{address: (size, hash of the masked code, [(offset, 'call' or 'data', address)])}, the image and its PE."""
    pe = pefile.PE(path, fast_load=True)
    im = pe.get_memory_mapped_image(max_virtual_address=0x10000000)
    pdata = next(s for s in pe.sections if s.Name.startswith(b'.pdata'))
    out = {}
    for i in range(pdata.VirtualAddress, pdata.VirtualAddress + pdata.Misc_VirtualSize - 11, 12):
        a, b, u = struct.unpack_from('<III', im, i)
        if a and b > a and u + 4 <= len(im) and not u & 1 and not (im[u] >> 3) & 4:        # a chained entry is part of another function
            code, refs = bytearray(im[a:b]), []
            for x in md.disasm(bytes(im[a:b]), a):
                o, end = x.address - a, x.address - a + x.size
                if x.disp_offset and x.disp_size == 4 and (im[x.address + x.modrm_offset] & 0xC7) == 5:
                    refs.append((o, 'data', x.address + x.size + struct.unpack_from('<i', im, x.address + x.disp_offset)[0]))
                    code[o + x.disp_offset:o + x.disp_offset + 4] = bytes(4)
                elif x.size >= 5 and (x.bytes[0] in (0xE8, 0xE9) or (x.bytes[0] == 0x0F and 0x80 <= x.bytes[1] < 0x90)):
                    t = x.operands[0].imm
                    if not a <= t < b:
                        refs.append((o, 'call', t))
                        code[end - 4:end] = bytes(4)
            out[a] = (b - a, hashlib.sha1(code).hexdigest(), refs)
    return out, im, pe


def pair(A, B):
    """({function here: function there}, {address here: address there})"""
    ga, gb = collections.defaultdict(list), collections.defaultdict(list)
    for t, g in ((A, ga), (B, gb)):
        for a, (n, h, _) in t.items():
            g[n, h].append(a)
    to, back = {}, {}

    def add(a, b):
        if a not in to and b not in back:
            to[a], back[b] = b, a
    for k, v in ga.items():
        if k[0] >= MIN_BYTES and len(v) == 1 and len(gb.get(k, ())) == 1:
            add(v[0], gb[k][0])
    sa, sb = sorted(A), sorted(B)
    ia, ib = {v: i for i, v in enumerate(sa)}, {v: i for i, v in enumerate(sb)}
    n = -1
    while n != len(to):
        n, votes = len(to), collections.defaultdict(collections.Counter)
        for a, b in to.items():
            for x, y in zip(A[a][2], B[b][2]):
                if x[1] == 'call' and x[2] in A and y[2] in B and A[x[2]][:2] == B[y[2]][:2]:
                    votes[x[2]][y[2]] += 1
        for x, c in votes.items():
            if len(c) == 1:
                add(x, next(iter(c)))
        for a, b in list(to.items()):
            for d in (1, -1):
                i, j = ia[a] + d, ib[b] + d
                while 0 <= i < len(sa) and 0 <= j < len(sb) and sa[i] not in to and sb[j] not in back and A[sa[i]][:2] == B[sb[j]][:2]:
                    add(sa[i], sb[j])
                    i, j = i + d, j + d
    votes = collections.defaultdict(collections.Counter)
    for a, b in to.items():
        for x, y in zip(A[a][2], B[b][2]):
            if x[1] == 'data':
                votes[x[2]][y[2]] += 1
    data = {}
    for a, c in votes.items():
        m = c.most_common(2)
        if len(m) == 1 or m[0][1] > 5 * m[1][1]:
            data[a] = m[0][0]
    return to, data


def main():
    A, _, _ = functions_of(settings()['image'])
    B, im, pe = functions_of(sys.argv[1])
    to, data = pair(A, B)
    print('%d of %d functions have the same code in 91923; %d addresses pair' % (len(to), len(A), len(data)))
    pe.parse_data_directories([pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_IMPORT']])
    slots = {x.address - pe.OPTIONAL_HEADER.ImageBase: x.name.decode() for d in pe.DIRECTORY_ENTRY_IMPORT for x in d.imports if x.name}
    path = os.path.join(ROOT, 'build', 'imports.json')
    j = json.load(open(path))
    known, new = set(j['slots']), 0
    for a, b in sorted(data.items()):
        k = va_key(a + BASE)
        if b in slots and k in known:
            old = j['named'].get(k)
            if old and old != slots[b]:
                print('  %s was named %s, is %s' % (k, old, slots[b]))
            new += old is None
            j['named'][k] = slots[b]
    j['named'] = dict(sorted(j['named'].items()))
    print('import slots: %d newly named, %d of %d in all' % (new, len(j['named']), len(j['slots'])))
    lo, zero, _ = datadefs.zero_from()
    ds = next(s for s in pe.sections if s.Name.startswith(b'.data'))
    decl, sv, n = datadefs.collect(), json.load(open(start_values.OUT)), 0
    used = collections.Counter(data.values())
    for a, b in sorted(data.items()):
        if not (lo <= a + BASE < zero and ds.VirtualAddress <= b < ds.VirtualAddress + ds.Misc_VirtualSize - 8 and used[b] == 1):
            continue
        k = va_key(a + BASE)
        e = decl.get(k)
        t = e and e['types'].most_common(1)[0][0]
        if t and t.replace('const ', '') in start_values.FORMAT:
            v = start_values.text(t, bytes(im[b:b + 8]))
            old = sv['values'].get(k)
            if old and old['value'] != v:
                print('  %s: %s in 93847, %s in 91923' % (k, old['value'], v))
            if old is None:
                sv['values'][k] = dict(value=v, type=t, va91923=va_key(b + BASE))
                n += 1
    sv['values'] = dict(sorted(sv['values'].items()))
    sv['note'] = 'Start values of variables, from their pairs in builds 93847 (tools/start_values.py) and 91923 (tools/pair91923.py).'
    print('start values: %d new, %d in all' % (n, len(sv['values'])))
    if '--write' in sys.argv:
        json.dump(j, open(path, 'w'), indent=1)
        json.dump(sv, open(start_values.OUT, 'w'), indent=1)


if __name__ == '__main__':
    main()
