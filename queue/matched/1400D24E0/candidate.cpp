struct Node_0000000140111770 { int nId; unsigned int nFlags; Node_0000000140111770* pNext; };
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

// The verified roster-link lookup, defined here (static, never inlined) so its clobbered registers are known.
__declspec(noinline)
// 0x0000000140111770
static Node_0000000140111770* sub_0000000140111770(int nId, int nOtherId)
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

extern int g_PlayerIndex;   // 0x0000000141DD2314

struct Unit;

struct UnitHeader_1400D24E0
{
    char pad00[8];
    int nUnitId;                   // 0x08
};
Unit* sub_000000014006B290(int nId);   // 0x000000014006B290
static inline unsigned int GetFlags_1400D24E0(int nGroupId, int nUnitId, int nMask)
{
    Node_0000000140111770* pLink = sub_0000000140111770(nGroupId, nUnitId);
    unsigned int nResult = 0;
    if (pLink)
        nResult = pLink->nFlags & nMask;
    return nResult;
}

// Returns 1 when the current player belongs to any group in the global list.
// 0x00000001400D24E0
int sub_00000001400D24E0()
{
    Unit_00000001400E7DA0* pGroup = g_0000000141DE5628;
    Unit* pPlayer = sub_000000014006B290(g_PlayerIndex);
    int nUnitId = -1;
    if (pPlayer)
        nUnitId = ((UnitHeader_1400D24E0*)pPlayer)->nUnitId;
    for (; pGroup; pGroup = pGroup->pNext)
    {
        if (GetFlags_1400D24E0(pGroup->nId, nUnitId, 8))
            return 1;
    }
    return 0;
}
