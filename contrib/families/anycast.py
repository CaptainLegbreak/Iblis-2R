#!/usr/bin/env python3
"""EnTT meta_any::try_cast<Type>, one instance per type (0x1405A4B90 and its 124 kin, all 219 bytes).

  python -I contrib/families/anycast.py scan                 list the open members (VA)
  python -I contrib/families/anycast.py gen 0xVA             print the candidate for one member
  contrib/families/run.sh anycast <chat id> contrib/families/anycast_slices/lane<N>.txt   (one lane's slice)

Each member calls the type's node accessor (static descriptor), its type-id function twice (index, id), and one of
two base finders (0x140548C50 or 0x1405EDE80); the any's operation numbers (type, data) come from the code. The
generated source compares equal as is: run tools/match.py 0xVA and submit.

What made it match (docs/MATCHING_LESSONS.md has the general rules):
- the node's type info is copied by value, but the base finder gets the predicate by const reference (by value
  gives movaps where the original has movups);
- the stored type is read (vtable call with the type operation) before type_id<Type>() is built;
- data() and the base cast read their function pointer into a local before the arguments are set;
- the string view has no constructor (value-initialised, so the zeroing uses xorps/movups).
"""
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from familylib import ROOT, BASE, image, functions, taken  # noqa: E402
import capstone  # noqa: E402

TEMPLATE = r'''// EnTT meta: meta_any::try_cast for one type (the type behind 0x@RVA@). Written by contrib/families/anycast.py.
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
    TypeInfo_@VA@() : nIndex(0), nId(0), tName() {}
    TypeInfo_@VA@(unsigned int nIndexIn, unsigned int nIdIn, StringView_@VA@ tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_@VA@& other) const { return nId == other.nId; }
};
@TDECL@

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_@VA@ GetTypeInfo_@VA@()
{
    const unsigned int nIndex = @TCALL@;
    const unsigned int nId = @TCALL@;
    return TypeInfo_@VA@(nIndex, nId, StringView_@VA@{});
}

@RDECL@

// The meta type node as this function reads it: its type info first.
struct TypeNode_@VA@
{
    TypeInfo_@VA@ tInfo;       // 0x00
};

@FDECL@

// A base link: its cast function at +0x18.
struct BaseNode_@VA@
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_@VA@
{
    ANY_OP_GET = 5,
    ANY_OP_TYPE = 8,
};

struct Any_@VA@;
typedef const void* (*AnyVtable_@VA@)(int nOp, const Any_@VA@* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_@VA@
{
    AnyVtable_@VA@ pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_@VA@* pNode;      // 0x20

    TypeInfo_@VA@ Type() const
    {
        TypeInfo_@VA@ tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_@VA@ pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_@VA@
{
    TypeInfo_@VA@ tInfo;
};
inline BaseNode_@VA@* FindBase_@VA@(const IsBase_@VA@& tPredicate, TypeNode_@VA@* pNode)
{
    return reinterpret_cast<BaseNode_@VA@*>(@FCALL@(
        reinterpret_cast<@ITYPE@*>(const_cast<IsBase_@VA@*>(&tPredicate)), reinterpret_cast<@ITYPE@*>(pNode)));
}

// 0x@VA16@
const void* sub_@VA16@(const Any_@VA@* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_@VA@ tInfo = ((TypeNode_@VA@*)@RCALL@)->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_@VA@ tStored = pAny->Type();
            return tStored == GetTypeInfo_@VA@() ? pAny->Data() : nullptr;
        }
        BaseNode_@VA@* pBase = FindBase_@VA@(IsBase_@VA@{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
'''

SIZE = 219
TEMPLATE_VA = 0x1405A4B90


def proto(v):
    p = os.path.join(ROOT, 'queue', 'matched', '%X' % v, 'candidate.cpp')
    if not os.path.exists(p):
        return 'Object_%X* sub_%016X()' % (v, v)
    src = open(p).read()
    m = re.search(r'\n([^\n]*\bsub_%016X\s*\([^)]*\))\s*\n?\{' % v, src)
    if not m:
        return 'Object_%X* sub_%016X()' % (v, v)
    return m.group(1).strip()


def disasm(img, va):
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
    return list(md.disasm(img.read(va - BASE, SIZE), va))


def skeleton(img, va):
    return [i.mnemonic for i in disasm(img, va)]


def gen(img, va):
    ins = disasm(img, va)
    calls = [int(i.op_str, 16) for i in ins if i.mnemonic == 'call' and i.op_str.startswith('0x')]
    resolver, typeid, typeid2, finder = calls
    assert typeid == typeid2
    ops = [int(re.search(r'\+ (0x[0-9a-f]+|\d+)\]', i.op_str).group(1), 0)
           for i in ins if i.mnemonic == 'lea' and i.op_str.startswith('ecx, [r')]
    op_type, op_get = ops[0], ops[1]
    m = re.match(r'(const\s+)?(\w+)\s*\*\s*sub_', proto(resolver))
    rconst, rtype = m.group(1) or '', m.group(2)
    m = re.match(r'(\w+)\s*\*\s*sub_\w+\((\w+)\s*\*', proto(finder))
    ltype, itype = m.group(1), m.group(2)
    s = TEMPLATE
    s = s.replace('@RDECL@', 'struct %s;\n%s%s* sub_%016X();   // 0x%016X' % (rtype, rconst, rtype, resolver, resolver))
    s = s.replace('@RCALL@', 'sub_%016X()' % resolver)
    s = s.replace('@TDECL@', 'int sub_%016X();   // 0x%016X' % (typeid, typeid)).replace('@TCALL@', 'sub_%016X()' % typeid)
    s = s.replace('@FDECL@', 'struct %s;\nstruct %s;\n%s* sub_%016X(%s* pTarget, %s* pInfo);   // 0x%016X'
                  % (itype, ltype, ltype, finder, itype, itype, finder))
    s = s.replace('@FCALL@', 'sub_%016X' % finder).replace('@ITYPE@', itype)
    s = s.replace('ANY_OP_GET = 5', 'ANY_OP_GET = %d' % op_get).replace('ANY_OP_TYPE = 8', 'ANY_OP_TYPE = %d' % op_type)
    s = s.replace('@VA@', '%X' % va).replace('@VA16@', '%016X' % va).replace('@RVA@', '%X' % resolver)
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
