from atom import w,W
Q='/home/claude/iblis-2r/queue/matched/'
def rep(s,a,b):
    assert a in s,a[:80]
    return s.replace(a,b)
s=open(Q+'1404491E0/candidate.cpp').read().replace('1404491E0','140449360')
s=rep(s,"void sub_00000001404484B0(Owner_140449360* pOwner, D2UnitStrc* pUnit, StatList* pStatList, Filter_140449360* pFilter);   // 0x00000001404484B0\n",
"void sub_0000000140448800(Owner_140449360* pOwner, D2UnitStrc* pUnit, StatList* pStatList, Filter_140449360* pFilter);   // 0x0000000140448800\nvoid sub_0000000140448AE0(D2UnitStrc* pUnit, StatList* pStatList, Filter_140449360* pFilter);   // 0x0000000140448AE0\nvoid sub_0000000140448DD0(Owner_140449360* pOwner, D2UnitStrc* pUnit, StatList* pStatList, Filter_140449360* pFilter);   // 0x0000000140448DD0\n")
s=rep(s,"""        if (pEntry && pEntry->nKind == 1)
            sub_00000001404484B0(pOwner, pUnit, pStatList, pFilter);
""","""        if (!pEntry)
            continue;
        switch (pEntry->nKind)
        {
        case 2:
            sub_0000000140448800(pOwner, pUnit, pStatList, pFilter);
            break;
        case 3:
            sub_0000000140448AE0(pUnit, pStatList, pFilter);
            break;
        case 4:
            sub_0000000140448DD0(pOwner, pUnit, pStatList, pFilter);
            break;
        }
""")
s=rep(s,"record of kind 1, hands the state's stat list to 0x1404484B0.","record of kind 2, 3 or 4, hands the state's stat list to that kind's function.")
w('140449360','a0',s)
s=open(Q+'140310880/candidate.cpp').read()
a=s.index("// Switches the skills")
B='''// Switches the skills that come with the items in hand, given the item in use: on for that one and off for the other. With
// none in use, the first item's skills go on, unless the player has to have them off.
// 0x0000000140283C20
void sub_0000000140283C20(Unit* pOwner, Unit* pUsed)
{
    Unit* pFirst = First(pOwner);
    if (!pUsed)
    {
        if (pFirst)
        {
            if (pOwner && pOwner->type == 1 && sub_0000000140284320((Unit_1402844D0*)pOwner))
                Toggle(pOwner, pFirst, 0);
            else
                Toggle(pOwner, pFirst, 1);
        }
    }
    else if (pUsed == pFirst)
    {
        Unit* pSecond = Second(pOwner);
        Toggle(pOwner, pFirst, 1);
        Toggle(pOwner, pSecond, 0);
    }
    else
    {
        Toggle(pOwner, pUsed, 1);
        Toggle(pOwner, pFirst, 0);
    }
}
'''
w('140283C20','a0',s[:a]+B)
s=open(Q+'14062B350/candidate.cpp').read().replace('1408342B0','140909900')
s=s[s.index("struct Registry_140909900;"):]
a=s.index("Storage_140909900* Assure("); 
C=s[a:]
b=C[C.index("    Listener_140909900* pEnd"):C.rindex("}")]
D='''Storage_140909900* Assure(Registry_140909900* pRegistry);   // 0x00000001405A7C50
// iblis: differs same accessor call with opaque pointer view; the verified prototype names the registry type.

struct Registry_1405A7C50;
struct Component_140909A50;
Component_140909A50* sub_0000000140909A50(Registry_1405A7C50* pRegistry, unsigned int nEntity);   // 0x0000000140909A50
struct System_140909900;
struct Argument_140909900;
bool sub_00000001409030F0(System_140909900* pSystem, unsigned int nEntity, Argument_140909900* pArgument, Component_140909A50* pComponent);   // 0x00000001409030F0

struct Pair_140909900
{
    unsigned int nKey;                      // 0x00
    unsigned int nEntity;                   // 0x04
};
struct Pairs_140909900
{
    char pad00[8];
    Registry_140909900* pRegistry;          // 0x08
    Pair_140909900* pData;                  // 0x10
    unsigned long long nSize;               // 0x18

    Pair_140909900* begin() { return pData; }
    Pair_140909900* end() { return pData + nSize; }
    // Looks from the hint on, then from the start.
    Pair_140909900* Find(unsigned int nKey, Pair_140909900* pHint)
    {
        Pair_140909900* const pEnd = end();
        for (Pair_140909900* p = pHint; p != pEnd; ++p)
        {
            if (p->nKey == nKey)
                return p;
        }
        for (Pair_140909900* p = begin(); p != pHint; ++p)
        {
            if (p->nKey == nKey)
                return p;
        }
        return end();
    }
};
struct Visitor_140909900
{
    Pairs_140909900* pPairs;                // 0x00
    Pair_140909900** ppHint;                // 0x08
    System_140909900* pSystem;              // 0x10

    void sub_0000000140909900(unsigned int nKey, Argument_140909900* pArgument);
};

inline void Remove(Registry_140909900* pRegistry, unsigned int nEntity)
{
    Storage_140909900* pStorage = Assure(pRegistry);
'''+b+'''}

// Updates the entity that a key stands for, and removes its component when the update asks for that.
// 0x0000000140909900
void Visitor_140909900::sub_0000000140909900(unsigned int nKey, Argument_140909900* pArgument)
{
    Pairs_140909900* pMap = pPairs;
    Pair_140909900* pFound = pMap->Find(nKey, *ppHint);
    if (pFound == pMap->end())
        return;
    *ppHint = pFound;
    const unsigned int nEntity = pFound->nEntity;
    if (!sub_00000001409030F0(pSystem, nEntity, pArgument, sub_0000000140909A50((Registry_1405A7C50*)pPairs->pRegistry, nEntity)))
        Remove(pPairs->pRegistry, nEntity);
}
'''
w('140909900','a0',s[:a]+D)
