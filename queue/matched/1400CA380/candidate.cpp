#include "D2Assert.h"

struct Unit;
Unit* sub_000000014006DD30(int nUnitId, int nUnitType);   // 0x000000014006DD30

// The unit's type-specific data, holding a cached pointer to its target unit and that unit's id and type.
struct UnitData_1400CA380
{
    char pad00[0x70];
    Unit* pTarget;                          // 0x70
    int nTargetType;                        // 0x78
    int nTargetId;                          // 0x7C
};

struct Unit_1400CA380
{
    int dwUnitType;                         // 0x00
    char pad04[0x34];
    UnitData_1400CA380* pUnitData;          // 0x38
};

// Drops the cached target pointer when the unit it names no longer resolves to it.
// 0x1400CA380
void sub_00000001400CA380(Unit_1400CA380* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    UnitData_1400CA380* pData = pUnit->pUnitData;
    D2_ASSERT(pData);
    if (pData->pTarget && sub_000000014006DD30(pData->nTargetId, pData->nTargetType) != pData->pTarget)
        pData->pTarget = nullptr;
}
