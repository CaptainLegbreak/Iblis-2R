struct Node_0000000140132E90 { int nId; Node_0000000140132E90* pNext; };
struct NodeList_0000000140132E90 { Node_0000000140132E90* pFirst; };
struct Node_00000001400E7DA0 { int nId; Node_00000001400E7DA0* pNext; };
struct Unit_00000001400E7DA0
{
    char pad0[0x48];
    int nId;
    char pad4C[0x70 - 0x4C];
    NodeList_0000000140132E90* pLinks;
    Node_00000001400E7DA0* pNodes;
    char pad80[0x148 - 0x80];
    Unit_00000001400E7DA0* pNext;
};
extern Unit_00000001400E7DA0* g_0000000141ED4900;   // 0x0000000141ED4900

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
    Unit_00000001400E7DA0* pUnit = g_0000000141ED4900;
    if (nId == -1)
        return nullptr;
    for (; pUnit; pUnit = pUnit->pNext)
    {
        if (HasNode(pUnit, nId))
            return pUnit;
    }
    return nullptr;
}

// 0x0000000140132E90
Node_0000000140132E90* sub_0000000140132E90(int nId, int nOtherId)
{
    Unit_00000001400E7DA0* pUnit = FindUnit(nId);
    if (!pUnit)
        return nullptr;
    NodeList_0000000140132E90* pLinks = pUnit->pLinks;
    if (!pLinks || nId == nOtherId)
        return nullptr;
    for (Node_0000000140132E90* pNode = pLinks->pFirst; pNode; pNode = pNode->pNext)
    {
        if (pNode->nId == nOtherId)
            return pNode;
    }
    return nullptr;
}
