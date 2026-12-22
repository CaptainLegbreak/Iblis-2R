#!/usr/bin/env python3
"""Checks the names two functions at one address may have (FOLDED_NAMES in tools/consistency.py). Run after any change
to it.

1. The image backs the entry: 0x1415377D0 allocates with new[], its unwind code calls 0x1405B4DA0, and with the entry the
   library's own source is EQUAL. Without the entry the same source is INCONSISTENT over the name and nothing else.
2. Taken: `operator delete` and `operator delete[]` at 0x1405B4DA0.
3. Must fail: any other name there, `operator delete[]` at another address that has a name, and at 0x1405B4DA0 itself
   `operator delete[]` with another prototype (unless a `differs` line says why, as ever).
4. Over every verified unit, the entry takes away no complaint but one about `operator delete[]` at 0x1405B4DA0, and adds none.
"""
import os, shutil, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from common import *
import consistency as C, match

VA, OTHER = '0x00000001405B4DA0', '0x0000000140BB4BD0'       # OTHER: a verified function with a name of its own
fails, tmp = [], tempfile.mkdtemp(prefix='iblis-folded-test-')
reg, img, entry = C.registry(), Image(settings()['image']), dict(C.FOLDED_NAMES)


def run(source):
    p = os.path.join(tmp, 'candidate.cpp')
    open(p, 'w').write(source)
    return match.run_build(va_key('1415377D0'), p, img, False, 'unit')


def said(line, va=VA):
    p = os.path.join(tmp, 'line.cpp')
    open(p, 'w').write('%s   // %s\n' % (line[0], va) + ''.join(x + '\n' for x in line[1:]))
    return C.check(p, reg=reg)


try:
    source = open(os.path.join(HERE, 'consistency_tests', 'folded_1415377D0.cpp')).read()
    r = run(source)
    if r['status'] != 'EQUAL':
        fails.append('1: with the entry: %s %s' % (r['status'], r['problems'][:2]))
    C.FOLDED_NAMES.clear()
    r = run(source)
    about = [p for p in r['problems'] if 'in the verified tree' in p or 'is declared' in p]
    if r['status'] != 'INCONSISTENT' or len(about) != 1 or VA not in about[0] or 'operator delete' not in about[0]:
        fails.append('1: without the entry: %s %s' % (r['status'], r['problems'][:3]))
    C.FOLDED_NAMES.update(entry)

    GOOD = [('void __cdecl operator delete(void* pMemory) noexcept;',), ('void __cdecl operator delete[](void* pMemory) noexcept;',),
            ('void operator delete[](void* p);',)]
    for line in GOOD:
        if said(line):
            fails.append('2: refused: %s %s' % (line[0], said(line)))
    BAD = [(('void FreeArray(void* pMemory);',), VA, 'under that name'),
           (('void* operator new[](unsigned long long nSize);',), VA, 'under that name'),
           (('void operator delete[](void* pMemory);',), OTHER, 'under that name'),
           (('int operator delete[](int nWhat, int nMore);',), VA, 'is declared'),
           (('void operator delete[](void* pMemory, unsigned long long nSize);',), VA, 'is declared')]
    if C.placeholder(reg['functions'].get(OTHER, {}).get('name', '')):
        BAD = [b for b in BAD if b[1] != OTHER]
        named = next(va for va, e in sorted(reg['functions'].items()) if not C.placeholder(e['name']) and va != VA
                     and e.get('proto') == 'void(void*)' and str(e.get('source')).startswith('definition') and '~' not in e['name'])
        BAD.append((('void operator delete[](void* pMemory);',), named, 'under that name'))
    for line, va, want in BAD:
        got = said(line, va)
        if not any(want in g for g in got):
            fails.append('3: taken at %s: %s %s' % (va, line[0], got))
    if said(('void operator delete[](void* pMemory, unsigned long long nSize);', '// iblis: differs the sized form')):
        fails.append('3: a differs line is not taken for the sized form')

    n = gone = 0
    for d in sorted(os.listdir(C.MATCHED)):
        p = os.path.join(C.MATCHED, d, 'candidate.cpp')
        if not os.path.exists(p):
            continue
        text = open(p, errors='replace').read()
        n += 1
        if 'delete' not in text and '1405B4DA0' not in text.upper():
            continue                # the entry is only read for this address
        with_entry = C.check(p, reg=reg)
        C.FOLDED_NAMES.clear()
        without = C.check(p, reg=reg)
        C.FOLDED_NAMES.update(entry)
        lost, new = [x for x in without if x not in with_entry], [x for x in with_entry if x not in without]
        gone += len(lost)
        if new or any(VA not in x or 'operator delete[]' not in text for x in lost):
            fails.append('4: 0x%s: %s %s' % (d, lost, new))
finally:
    shutil.rmtree(tmp, ignore_errors=True)

for f in fails:
    print('FAIL', f)
print('%d verified units read, %d complaint(s) taken away' % (n, gone) if not fails else '%d failure(s)' % len(fails))
print('ok' if not fails else 'failed')
sys.exit(1 if fails else 0)
