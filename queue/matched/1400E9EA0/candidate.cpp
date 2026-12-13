struct Node_00000001400E7DA0 { int nId; Node_00000001400E7DA0* pNext; };
struct Unit_00000001400E7DA0
{
    char pad0[0x48];
    int nId;
    char pad4C[0x78 - 0x4C];
    Node_00000001400E7DA0* pNodes;
    char pad80[0x148 - 0x80];
    Unit_00000001400E7DA0* pNext;
};
extern Unit_00000001400E7DA0* g_0000000141ED4900;   // 0x0000000141ED4900
extern int g_PlayerIndex;   // 0x0000000141EBE5EC

struct Unit;

struct UnitHeader_1400E9EA0
{
    char pad00[8];
    int nUnitId;                   // 0x08
};
Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
int sub_0000000140132FE0(int nGroupId, int nUnitId, int nFlags);   // 0x0000000140132FE0

// Returns 1 when the current player belongs to any group in the global list.
// 0x00000001400E9EA0
int sub_00000001400E9EA0()
{
    Unit_00000001400E7DA0* pGroup = g_0000000141ED4900;
    Unit* pPlayer = sub_0000000140073B10(g_PlayerIndex);
    int nUnitId = -1;
    if (pPlayer)
        nUnitId = ((UnitHeader_1400E9EA0*)pPlayer)->nUnitId;
    for (; pGroup; pGroup = pGroup->pNext)
    {
        if (sub_0000000140132FE0(pGroup->nId, nUnitId, 8))
            return 1;
    }
    return 0;
}
