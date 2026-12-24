struct Node_00000001400E7DA0 { int nId; Node_00000001400E7DA0* pNext; };
struct Unit_00000001400E7DA0
{
    char pad0[0x48];
    int nId;
    char pad4C[0x5A - 0x4C];
    unsigned short wPartyId;   // 0x5A
    char pad5C[0x78 - 0x5C];
    Node_00000001400E7DA0* pNodes;
    char pad80[0x148 - 0x80];
    Unit_00000001400E7DA0* pNext;
};
extern Unit_00000001400E7DA0* g_0000000141DE5628;   // 0x0000000141DE5628

struct Relation_140111770
{
    int unk0x00;
    int nFlags;                             // 0x04
};
Relation_140111770* sub_0000000140111770(int nOwner, int nOther);   // 0x0000000140111770
// iblis: differs the same parameters, under the types this unit uses
inline int CLIENT_CheckRelation(unsigned long long nOwner, int nOther, unsigned long long nMask)
{
    Relation_140111770* pRelation = sub_0000000140111770(nOwner, nOther);
    return pRelation ? pRelation->nFlags & nMask : 0;
}

static bool HasNode(Unit_00000001400E7DA0* pUnit, int nId)
{
    if (pUnit->nId == nId)
        return true;
    for (Node_00000001400E7DA0* pNode = pUnit->pNodes; pNode; pNode = pNode->pNext)
    {
        if (pNode->nId == nId)
            return true;
    }
    return false;
}

static Unit_00000001400E7DA0* FindUnit(int nId)
{
    Unit_00000001400E7DA0* pUnit = g_0000000141DE5628;
    if (nId == -1)
        return nullptr;
    for (; pUnit; pUnit = pUnit->pNext)
    {
        if (HasNode(pUnit, nId))
            return pUnit;
    }
    return nullptr;
}

// Whether the two players' relation is not friendly: false when they share a party (0xFFFF is none) or when
// 0x140111770 finds flag 8 clear between them; true when either is not on the roster.
// 0x00000001400D1F30
int sub_00000001400D1F30(int nFirstId, int nSecondId)
{
    Unit_00000001400E7DA0* pFirst = FindUnit(nFirstId);
    Unit_00000001400E7DA0* pSecond = FindUnit(nSecondId);
    if (!pFirst || !pSecond)
        return 1;
    if (pFirst->wPartyId == pSecond->wPartyId && pFirst->wPartyId != 0xFFFF)
        return 0;
    if (CLIENT_CheckRelation(pFirst->nId, pSecond->nId, 8))
        return 1;
    return 0;
}
