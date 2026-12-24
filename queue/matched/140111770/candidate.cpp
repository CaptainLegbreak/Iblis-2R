struct Node_0000000140111770 { int nId; Node_0000000140111770* pNext; };
struct NodeList_0000000140111770 { Node_0000000140111770* pFirst; };
struct Node_00000001400E7DA0 { int nId; Node_00000001400E7DA0* pNext; };
struct Unit_00000001400E7DA0
{
    char pad0[0x48];
    int nId;
    char pad4C[0x70 - 0x4C];
    NodeList_0000000140111770* pLinks;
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

// 0x0000000140111770
Node_0000000140111770* sub_0000000140111770(int nId, int nOtherId)
{
    Unit_00000001400E7DA0* pUnit = FindUnit(nId);
    if (!pUnit)
        return nullptr;
    NodeList_0000000140111770* pLinks = pUnit->pLinks;
    if (!pLinks || nId == nOtherId)
        return nullptr;
    for (Node_0000000140111770* pNode = pLinks->pFirst; pNode; pNode = pNode->pNext)
    {
        if (pNode->nId == nOtherId)
            return pNode;
    }
    return nullptr;
}
