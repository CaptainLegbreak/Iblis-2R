#!/usr/bin/env python3
"""EnTT meta_any::allow_cast<Type>, one instance per type (0x1405A40F0 and its 22 kin, all 249 bytes).

  python -I contrib/families/allowcast.py scan          list the open members (VA)
  python -I contrib/families/allowcast.py gen 0xVA      print the candidate for one member
  contrib/families/run.sh allowcast <chat id>

Each member calls the type's try_cast (contrib/families/anycast.py), the type's node accessor, one of two
conversion finders, and the any swap 0x1401AE050, then destroys the swapped-out temporary. Needs C++17 (the
conversion's returned meta_any is built in place). The rules from anycast.py hold here too; the node is read into
a local before the accessor call.
"""
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from familylib import ROOT, BASE, image, functions, taken  # noqa: E402
import capstone  # noqa: E402

TEMPLATE = r'''// EnTT meta: meta_any::allow_cast for one type: a direct cast, or a conversion assigned back into the any.
// Written by contrib/families/allowcast.py.
// iblis: std:c++17
struct StringView_@VA@
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_@VA@
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_@VA@ tName;     // 0x08
};

@CDECL@

@RDECL@

@FDECL@

struct Callable_1401AE050;
void sub_00000001401AE050(Callable_1401AE050* pFirst, Callable_1401AE050* pSecond);   // 0x00000001401AE050

struct MetaAny_@VA@;

// The meta type node as this function reads it: its type info first, its destructor at +0x90.
struct TypeNode_@VA@
{
    TypeInfo_@VA@ tInfo;       // 0x00
    void* apUnk18[15];
    void (*pfnDtor)(void* pInstance);   // 0x90
};

// A conversion link: its conversion function at +0x18.
struct ConvNode_@VA@
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    MetaAny_@VA@ (*pfnConv)(const void* pInstance);   // 0x18
};

enum AnyOperation_@VA@
{
    ANY_OP_DESTROY = 2,
    ANY_OP_REF = 4,
    ANY_OP_GET = 5,
};

typedef void* (*AnyVtable_@VA@)(int nOp, const MetaAny_@VA@* pAny, void* pOther);

// meta_any: the type-erased storage (operation table first), its own vtable and the meta type node.
struct MetaAny_@VA@
{
    AnyVtable_@VA@ pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    void* pStorage10;               // 0x10
    void* pVtable;                  // 0x18
    TypeNode_@VA@* pNode;      // 0x20

    const void* Data() const
    {
        AnyVtable_@VA@ pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
    ~MetaAny_@VA@()
    {
        if (pNode)
        {
            void (*pfnDtor)(void*) = pNode->pfnDtor;
            if (pfnDtor)
                pfnDtor(pfnVtable(ANY_OP_REF, this, nullptr));
        }
        pfnVtable(ANY_OP_DESTROY, this, nullptr);
    }
};

template <class T>
inline void Swap_@VA@(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

inline void SwapAny_@VA@(MetaAny_@VA@& lhs, MetaAny_@VA@& rhs)
{
    sub_00000001401AE050((Callable_1401AE050*)&lhs, (Callable_1401AE050*)&rhs);
    Swap_@VA@(lhs.pVtable, rhs.pVtable);
    Swap_@VA@(lhs.pNode, rhs.pNode);
}

// The find_if predicate: it captures the type info by value.
struct IsConv_@VA@
{
    TypeInfo_@VA@ tInfo;
};
inline ConvNode_@VA@* FindConv_@VA@(const IsConv_@VA@& tPredicate, TypeNode_@VA@* pNode)
{
    return reinterpret_cast<ConvNode_@VA@*>(@FCALL@(
        reinterpret_cast<@KTYPE@*>(const_cast<IsConv_@VA@*>(&tPredicate)), reinterpret_cast<@TTYPE@*>(pNode)));
}

// 0x@VA16@
bool sub_@VA16@(MetaAny_@VA@* pAny)
{
    if (@CCALL@(reinterpret_cast<const @CTYPE@*>(pAny)))
        return true;
    if (TypeNode_@VA@* pNode = pAny->pNode)
    {
        ConvNode_@VA@* pConv = FindConv_@VA@(
            IsConv_@VA@{ ((TypeNode_@VA@*)@RCALL@)->tInfo }, pNode);
        if (pConv)
        {
            MetaAny_@VA@ (*pfnConv)(const void*) = pConv->pfnConv;
            MetaAny_@VA@ tConverted = pfnConv(pAny->Data());
            SwapAny_@VA@(tConverted, *pAny);
            return true;
        }
    }
    return false;
}
'''

SIZE = 249
TEMPLATE_VA = 0x1405A40F0


def proto(v, default):
    p = os.path.join(ROOT, 'queue', 'matched', '%X' % v, 'candidate.cpp')
    if not os.path.exists(p):
        p = os.path.join(ROOT, 'queue', 'submitted', '%X' % v, 'candidate.cpp')
    if not os.path.exists(p):
        return default
    src = open(p).read()
    m = re.search(r'\n([^\n]*\bsub_%016X\s*\([^)]*\))\s*\n?\{' % v, src)
    return m.group(1).strip() if m else default


def disasm(img, va):
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
    return list(md.disasm(img.read(va - BASE, SIZE), va))


def skeleton(img, va):
    return [i.mnemonic for i in disasm(img, va)]


def gen(img, va):
    calls = [int(i.op_str, 16) for i in disasm(img, va) if i.mnemonic == 'call' and i.op_str.startswith('0x')]
    trycast, resolver, finder = calls[0], calls[1], calls[2]
    m = re.match(r'const void\s*\*\s*sub_\w+\(const (\w+)\s*\*', proto(trycast, 'const void* sub_%016X(const Any_%X* pAny)' % (trycast, trycast)))
    ctype = m.group(1)
    m = re.match(r'(const\s+)?(\w+)\s*\*\s*sub_', proto(resolver, 'Object_%X* sub_%016X()' % (resolver, resolver)))
    rconst, rtype = m.group(1) or '', m.group(2)
    m = re.match(r'(\w+)\s*\*\s*sub_\w+\((\w+)\s*\*\s*\w+,\s*(\w+)\s*\*', proto(finder, ''))
    ltype, ktype, ttype = m.group(1), m.group(2), m.group(3)
    s = TEMPLATE
    s = s.replace('@CDECL@', 'struct %s;\nconst void* sub_%016X(const %s* pAny);   // 0x%016X' % (ctype, trycast, ctype, trycast))
    s = s.replace('@CCALL@', 'sub_%016X' % trycast).replace('@CTYPE@', ctype)
    s = s.replace('@RDECL@', 'struct %s;\n%s%s* sub_%016X();   // 0x%016X' % (rtype, rconst, rtype, resolver, resolver))
    s = s.replace('@RCALL@', 'sub_%016X()' % resolver)
    decl = 'struct %s;\n' % ktype + ('struct %s;\n' % ttype if ttype != ktype else '') + 'struct %s;\n' % ltype
    s = s.replace('@FDECL@', decl + '%s* sub_%016X(%s* pKey, %s* pTree);   // 0x%016X' % (ltype, finder, ktype, ttype, finder))
    s = s.replace('@FCALL@', 'sub_%016X' % finder).replace('@KTYPE@', ktype).replace('@TTYPE@', ttype)
    s = s.replace('@VA@', '%X' % va).replace('@VA16@', '%016X' % va)
    return s


def main():
    img = image()
    if sys.argv[1] == 'scan':
        want = skeleton(img, TEMPLATE_VA)
        done = taken()
        for f in functions():
            if len(f) < 3 or f[1] != SIZE or f[2] == 'middleware':
                continue
            va = int(f[0], 16)
            if '%X' % va in done:
                continue
            if skeleton(img, va) == want:
                print('0x%016X' % va)
    elif sys.argv[1] == 'gen':
        sys.stdout.write(gen(img, int(sys.argv[2], 16)))


if __name__ == '__main__':
    main()
