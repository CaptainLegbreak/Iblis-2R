struct Node_00000001400E7DA0 { int nId; Node_00000001400E7DA0* pNext; };
struct Unit_00000001400E7DA0
{
    char pad0[0x48];
    int nId;
    int nValue;                                // 0x4C
    char pad50[0x78 - 0x50];
    Node_00000001400E7DA0* pNodes;
    char pad80[0x148 - 0x80];
    Unit_00000001400E7DA0* pNext;
};
extern Unit_00000001400E7DA0* g_0000000141DE5628;   // 0x0000000141DE5628

struct Unit
{
    char pad0[8];
    int id;                               // 0x08
};
Unit* sub_000000014006B290(int nId);   // 0x000000014006B290
extern int g_PlayerIndex;   // 0x0000000141DD2314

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

static Unit_00000001400E7DA0* Find(int nId)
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

// Returns the value of the entry that holds the id, unless the id is the current unit's or nothing holds it.
// 0x00000001400D2550
int sub_00000001400D2550(int nId)
{
    int nCurrent = -1;
    Unit_00000001400E7DA0* pEntry = Find(nId);
    Unit* pUnit = sub_000000014006B290(g_PlayerIndex);
    if (pUnit)
        nCurrent = pUnit->id;
    if (nId == nCurrent || !pEntry)
        return 0;
    return pEntry->nValue;
}
