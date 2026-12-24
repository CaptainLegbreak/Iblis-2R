struct Node_00000001400E7DA0 { int nId; Node_00000001400E7DA0* pNext; };
struct Unit_00000001400E7DA0
{
    char pad0[0x48];
    int nId;
    char pad4C[0x5A - 0x4C];
    unsigned short wPartyId;
    char pad5C[0x78 - 0x5C];
    Node_00000001400E7DA0* pNodes;
    char pad80[0x148 - 0x80];
    Unit_00000001400E7DA0* pNext;
};
extern Unit_00000001400E7DA0* g_0000000141DE5628;   // 0x0000000141DE5628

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

// Whether the units found by the two ids are in the same party (0xFFFF is no party).
// 0x1400D2430
int sub_00000001400D2430(int nFirstId, int nSecondId)
{
    Unit_00000001400E7DA0* pFirst = FindUnit(nFirstId);
    Unit_00000001400E7DA0* pSecond = FindUnit(nSecondId);
    if (pFirst && pSecond && pFirst->wPartyId == pSecond->wPartyId && pFirst->wPartyId != 0xFFFF)
        return 1;
    return 0;
}
