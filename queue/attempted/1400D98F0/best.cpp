#include "D2Assert.h"
struct D2StatListStrc
{
    char pad00[0x1C];
    int flags;                              // 0x1C
    char pad20[0xAF0 - 0x20];
    unsigned int StatFlags[2];              // 0xAF0
};
struct D2PlayerDataStrc
{
    char pad000[0x1C8];
    int n1C8;                               // 0x1C8
    int n1CC;                               // 0x1CC
    int n1D0;                               // 0x1D0
    int n1D4;                               // 0x1D4
    char pad1D8[8];
    int n1E0;                               // 0x1E0
};
struct D2UnitStrc
{
    int type;                               // 0x00
    char pad04[0xC];
    D2PlayerDataStrc* playerData;           // 0x10
    char pad18[0x88 - 0x18];
    D2StatListStrc* stats;                  // 0x88
    char pad90[0x1BD - 0x90];
    unsigned char tableIndex;               // 0x1BD
};
struct D2DataTablesStrc { char padding[0x298]; int nStatesTxtRecordCount; };
struct D2DataTablesSlotStrc { D2DataTablesStrc* pDataTables; void* pUnused; };
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
struct Action_1400D98F0
{
    void* p00;
    D2UnitStrc* pUnit;                      // 0x08
    D2UnitStrc* pTarget;                    // 0x10
    char pad18[0xC];
    int nMode;                              // 0x24
};
extern int g_0000000141DD2364;   // 0x0000000141DD2364
extern bool g_0000000141DCF2ED;   // 0x0000000141DCF2ED
int sub_00000001402817F0(D2UnitStrc* first, D2UnitStrc* second);   // 0x00000001402817F0
int UNITS_TestCollisionBetweenInteractingUnits(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2, int nCollisionMask);   // 0x000000014023C470
void sub_00000001400B5040(int nArg, D2UnitStrc* pUnit, int nX, int nY);   // 0x00000001400B5040

static __forceinline int GetStateCount(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables->nStatesTxtRecordCount;
}
static __forceinline int STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    if (!pUnit)
        return 0;
    switch (pUnit->type)
    {
    case 0:
    case 1:
    case 3:
        break;
    default:
        return 0;
    }
    if (nState >= GetStateCount(pUnit->tableIndex))
        return 0;
    D2StatListStrc* pList = pUnit->stats;
    if (pList && pList->flags < 0)
        return pList->StatFlags[nState >> 5] & (1 << (nState & 31));
    return 0;
}
struct SkillId { int n; SkillId(const int& a) : n(0) { n = a; } operator int() const { return n; } };
static __forceinline int GetWalkMode(D2UnitStrc* pUnit) { return STATES_CheckState(pUnit, 7) ? SkillId(19) : SkillId(43); }
inline void PLAYER_SetAction(int nMode, D2UnitStrc* pUnit, int nX, int nY, int nFlag)
{
    if (!pUnit || pUnit->type != 0)
        return;
    if (!pUnit->playerData)
        return;
    pUnit->playerData->n1C8 = 1;
    pUnit->playerData->n1CC = nMode;
    pUnit->playerData->n1D0 = nX;
    pUnit->playerData->n1D4 = nY;
    pUnit->playerData->n1E0 = nFlag;
}

// Starts the action at once when the unit is near its target, or walks there first.
// 0x00000001400D98F0
void sub_00000001400D98F0(Action_1400D98F0* pAction, int nY)
{
    g_0000000141DD2364 = 1;
    if ((unsigned int)sub_00000001402817F0(pAction->pTarget, pAction->pUnit) > 2
        || UNITS_TestCollisionBetweenInteractingUnits(pAction->pTarget, pAction->pUnit, 0x804))
    {
        sub_00000001400B5040(pAction->nMode, pAction->pUnit, 0, nY);
        g_0000000141DCF2ED = true;
        D2UnitStrc* pUnit = pAction->pUnit;
        PLAYER_SetAction(GetWalkMode(pUnit), pUnit, 0, nY, 0);
        return;
    }
    D2UnitStrc* pUnit = pAction->pUnit;
    sub_00000001400B5040(GetWalkMode(pUnit), pUnit, 0, nY);
}
