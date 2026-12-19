#!/usr/bin/env python3
"""Type-descriptor accessors: `static Object s; return &s;` whose object starts with a type info (index, id, empty
name) and then fixed fields, two of which point back at the accessor (0x1405450C0, 0x14082D3B0 and their kin).

  python -I contrib/families/typedesc.py scan          list the open members (VA, size, form)
  python -I contrib/families/typedesc.py gen 0xVA      print a candidate for one member

Forms: 'inline' (the type-info getter is inlined: two calls to the id function, the name built on the stack) and
'call' (the getter is called with the object as its hidden return pointer). The PGO layout and the split unwind data
these need are handled by match.py (docs/MATCHING_LESSONS.md, "Split unwind data")."""
import json
import os
import re
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'tools'))
from common import Image, settings  # noqa: E402
import capstone  # noqa: E402

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..')
HEADER, FOOTER = 0x14156E2CC, 0x14156E26C


def rip_target(i):
    m = re.search(r'\[rip ([+-]) (0x[0-9a-f]+)\]', i.op_str)
    if not m:
        return None
    return i.address + i.size + int(m.group(2), 16) * (1 if m.group(1) == '+' else -1)


def analyse(img, va, size):
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
    ins = list(md.disasm(img.read(va - 0x140000000, size), va))
    if not any(i.mnemonic == 'call' and i.op_str == hex(HEADER) for i in ins):
        return None
    obj = None
    for i in reversed(ins):          # the accessor returns lea rax, [object]
        if i.mnemonic == 'lea' and i.op_str.startswith('rax,'):
            obj = rip_target(i)
            break
    if obj is None:
        return None
    calls = [int(i.op_str, 16) for i in ins if i.mnemonic == 'call' and i.op_str.startswith('0x')
             and int(i.op_str, 16) not in (HEADER, FOOTER)]
    n30 = cb = q3c = None
    fn = {}
    last_lea = None
    for i in ins:
        t = rip_target(i)
        if i.mnemonic == 'lea' and i.op_str.startswith('rax,'):
            last_lea = t
        if i.mnemonic == 'mov' and t is not None and i.op_str.startswith('qword ptr [rip'):
            off = t - obj
            src = i.op_str.split(', ')[-1]
            imm = int(src, 0) if re.match(r'^(0x[0-9a-f]+|\d+)$', src) else (0 if src in ('rdx', 'edx') else None)
            if off == 0x30:
                n30 = imm
            if off == 0x3C:
                q3c = imm
            if off in (0x50, 0x58, 0x60) and src == 'rax':
                fn[off] = last_lea
    if None in (n30, q3c) or sorted(fn) != [0x50, 0x58, 0x60] or va not in (fn[0x58], fn[0x60]):
        return None
    cb = fn[0x50]
    if len(calls) == 2 and calls[0] == calls[1]:
        form = 'inline'
    elif len(calls) == 1:
        form = 'call'
    else:
        return None
    return dict(form=form, getter=calls[0], n30=n30, cb=cb, n3c=q3c & 0xFFFFFFFF, n40=q3c >> 32,
                f58=fn[0x58], f60=fn[0x60])


def gen(va, a):
    V = '%X' % va
    g = '%X' % a['getter']
    if a['form'] == 'inline':
        tag = V
        getter = '''int sub_%016X();   // 0x%016X

// The type's info: its index and id (both from the shared counter, taken once) and an empty name.
__forceinline TypeInfo_%s GetTypeInfo_%s()
{
    const unsigned int nIndex = sub_%016X();
    const unsigned int nId = sub_%016X();
    return TypeInfo_%s(nIndex, nId, StringView_%s());
}
''' % (a['getter'], a['getter'], tag, tag, a['getter'], a['getter'], tag, tag)
        init = 'GetTypeInfo_%s()' % tag
    else:
        tag = g
        getter = 'TypeInfo_%s sub_%016X();   // 0x%016X\n' % (tag, a['getter'], a['getter'])
        init = 'sub_%016X()' % a['getter']
    other = [f for f in (a['f58'], a['f60']) if f != va]
    otherdecl = ''.join('Object_%s* sub_%016X();   // 0x%016X\n' % (V, f, f) for f in sorted(set(other)))
    name = lambda f: 'sub_%016X' % f
    return '''// Returns a function-local static type descriptor, built on first use: its type info and then its fields, two of
// which point back at this accessor. Written by contrib/families/typedesc.py.
struct StringView_%(t)s
{
    const char* szData;
    unsigned long long nLength;

    StringView_%(t)s() : szData(nullptr), nLength(0) {}
};

struct TypeInfo_%(t)s
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_%(t)s tName;     // 0x08

    TypeInfo_%(t)s(unsigned int nIndexIn, unsigned int nIdIn, StringView_%(t)s tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
};

%(getter)sint sub_%(cb)016X();   // 0x%(cb)016X

struct Object_%(v)s;
Object_%(v)s* sub_%(va)016X();
%(otherdecl)s
typedef int (*Callback_%(v)s)();
typedef Object_%(v)s* (*Accessor_%(v)s)();

struct Object_%(v)s
{
    TypeInfo_%(t)s typeInfo;            // 0x00
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    void* p20;                              // 0x20
    void* p28;                              // 0x28
    unsigned long long n30;                 // 0x30
    int n38;                                // 0x38
    int n3C;                                // 0x3C
    int n40;                                // 0x40
    short n44;                              // 0x44
    unsigned long long n48;                 // 0x48
    Callback_%(v)s pfn50;               // 0x50
    Accessor_%(v)s pfn58;               // 0x58
    Accessor_%(v)s pfn60;               // 0x60
    unsigned long long n68;                 // 0x68
    void* p70;                              // 0x70
    void* p78;                              // 0x78
    void* p80;                              // 0x80
    void* p88;                              // 0x88
    unsigned long long n90;                 // 0x90

    __forceinline Object_%(v)s()
        : typeInfo(%(init)s)
    {
        n18 = 0;
        p20 = nullptr;
        p28 = nullptr;
        n30 = %(n30)#x;
        n38 = 0;
        n3C = %(n3c)#x;
        n40 = %(n40)#x;
        n44 = 0;
        n48 = 0;
        pfn50 = sub_%(cb)016X;
        pfn58 = %(f58)s;
        pfn60 = %(f60)s;
        n68 = 0;
        p70 = nullptr;
        p78 = nullptr;
        p80 = nullptr;
        p88 = nullptr;
        n90 = 0;
    }
};

// 0x%(va)016X
Object_%(v)s* sub_%(va)016X()
{
    static Object_%(v)s s_object;
    return &s_object;
}
''' % dict(t=tag, v=V, va=va, cb=a['cb'], n30=a['n30'], getter=getter, init=init, n3c=a['n3c'], n40=a['n40'],
                f58=name(a['f58']), f60=name(a['f60']), otherdecl=otherdecl)


def main():
    img = Image(settings()["image"])
    funcs = json.load(open(os.path.join(ROOT, 'build', 'functions.json')))['functions']
    sizes = {int(v, 16): s for v, s, *_ in funcs}
    if sys.argv[1] == 'scan':
        for v, s, *_ in funcs:
            if not 200 <= s <= 320:
                continue
            k = v[2:].lstrip('0').upper()
            if any(os.path.exists(os.path.join(ROOT, 'queue', d, k)) for d in ('matched', 'submitted')):
                continue
            a = analyse(img, int(v, 16), s)
            if a:
                print('%s %d %s' % (v, s, a['form']))
    elif sys.argv[1] == 'gen':
        va = int(sys.argv[2], 16)
        a = analyse(img, va, sizes[va])
        if not a:
            sys.exit('not a type-descriptor accessor: %#x' % va)
        sys.stdout.write(gen(va, a))


if __name__ == '__main__':
    main()
