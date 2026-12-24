from atom import w,W
Q='/home/claude/iblis-2r/queue/matched/'
def rep(s,a,b):
    assert a in s,a[:80]
    return s.replace(a,b)
s=open(Q+'1403FDBD0/candidate.cpp').read().replace('1403FDBD0','1403FDD50')
s=rep(s,"void sub_00000001403FCEA0(Owner_1403FDD50* pOwner, D2UnitStrc* pUnit, StatList* pStatList, Filter_1403FDD50* pFilter);   // 0x00000001403FCEA0\n",
"void sub_00000001403FD1F0(Owner_1403FDD50* pOwner, D2UnitStrc* pUnit, StatList* pStatList, Filter_1403FDD50* pFilter);   // 0x00000001403FD1F0\nvoid sub_00000001403FD4D0(D2UnitStrc* pUnit, StatList* pStatList, Filter_1403FDD50* pFilter);   // 0x00000001403FD4D0\nvoid sub_00000001403FD7C0(Owner_1403FDD50* pOwner, D2UnitStrc* pUnit, StatList* pStatList, Filter_1403FDD50* pFilter);   // 0x00000001403FD7C0\n")
s=rep(s,"""        if (pEntry && pEntry->nKind == 1)
            sub_00000001403FCEA0(pOwner, pUnit, pStatList, pFilter);
""","""        if (!pEntry)
            continue;
        switch (pEntry->nKind)
        {
        case 2:
            sub_00000001403FD1F0(pOwner, pUnit, pStatList, pFilter);
            break;
        case 3:
            sub_00000001403FD4D0(pUnit, pStatList, pFilter);
            break;
        case 4:
            sub_00000001403FD7C0(pOwner, pUnit, pStatList, pFilter);
            break;
        }
""")
s=rep(s,"record of kind 1, hands the state's stat list to 0x1403FCEA0.","record of kind 2, 3 or 4, hands the state's stat list to that kind's function.")
w('1403FDD50','a0',s)
s=open(Q+'1402C7850/candidate.cpp').read()
a=s.index("// Switches the skills")
B='''// Switches the skills that come with the items in hand, given the item in use: on for that one and off for the other. With
// none in use, the first item's skills go on, unless the player has to have them off.
// 0x000000014023CC80
void sub_000000014023CC80(Unit* pOwner, Unit* pUsed)
{
    Unit* pFirst = First(pOwner);
    if (!pUsed)
    {
        if (pFirst)
        {
            if (pOwner && pOwner->type == 1 && sub_000000014023D330((Unit_14023D4E0*)pOwner))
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
w('14023CC80','a0',s[:a]+B)
s=open(Q+'1405BB9E0/candidate.cpp').read().replace('1407C3170','1408982E0')
s=s[s.index("struct Registry_1408982E0;"):]
a=s.index("Storage_1408982E0* Assure("); 
C=s[a:]
b=C[C.index("    Listener_1408982E0* pEnd"):C.rindex("}")]
D='''Storage_1408982E0* Assure(Registry_1408982E0* pRegistry);   // 0x0000000140539320
// iblis: differs same accessor call with opaque pointer view; the verified prototype names the registry type.

struct Registry_140539320;
struct Component_140898430;
Component_140898430* sub_0000000140898430(Registry_140539320* pRegistry, unsigned int nEntity);   // 0x0000000140898430
struct System_1408982E0;
struct Argument_1408982E0;
bool sub_0000000140891B50(System_1408982E0* pSystem, unsigned int nEntity, Argument_1408982E0* pArgument, Component_140898430* pComponent);   // 0x0000000140891B50

struct Pair_1408982E0
{
    unsigned int nKey;                      // 0x00
    unsigned int nEntity;                   // 0x04
};
struct Pairs_1408982E0
{
    char pad00[8];
    Registry_1408982E0* pRegistry;          // 0x08
    Pair_1408982E0* pData;                  // 0x10
    unsigned long long nSize;               // 0x18

    Pair_1408982E0* begin() { return pData; }
    Pair_1408982E0* end() { return pData + nSize; }
    // Looks from the hint on, then from the start.
    Pair_1408982E0* Find(unsigned int nKey, Pair_1408982E0* pHint)
    {
        Pair_1408982E0* const pEnd = end();
        for (Pair_1408982E0* p = pHint; p != pEnd; ++p)
        {
            if (p->nKey == nKey)
                return p;
        }
        for (Pair_1408982E0* p = begin(); p != pHint; ++p)
        {
            if (p->nKey == nKey)
                return p;
        }
        return end();
    }
};
struct Visitor_1408982E0
{
    Pairs_1408982E0* pPairs;                // 0x00
    Pair_1408982E0** ppHint;                // 0x08
    System_1408982E0* pSystem;              // 0x10

    void sub_00000001408982E0(unsigned int nKey, Argument_1408982E0* pArgument);
};

inline void Remove(Registry_1408982E0* pRegistry, unsigned int nEntity)
{
    Storage_1408982E0* pStorage = Assure(pRegistry);
'''+b+'''}

// Updates the entity that a key stands for, and removes its component when the update asks for that.
// 0x00000001408982E0
void Visitor_1408982E0::sub_00000001408982E0(unsigned int nKey, Argument_1408982E0* pArgument)
{
    Pairs_1408982E0* pMap = pPairs;
    Pair_1408982E0* pFound = pMap->Find(nKey, *ppHint);
    if (pFound == pMap->end())
        return;
    *ppHint = pFound;
    const unsigned int nEntity = pFound->nEntity;
    if (!sub_0000000140891B50(pSystem, nEntity, pArgument, sub_0000000140898430((Registry_140539320*)pPairs->pRegistry, nEntity)))
        Remove(pPairs->pRegistry, nEntity);
}
'''
w('1408982E0','a0',s[:a]+D)
