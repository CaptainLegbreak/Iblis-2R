#include "D2Assert.h"

struct Unit_140281AC0
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x0C];
    void* pUnitData;                        // 0x10
};

// Returns the player unit's data at 0x10 (the unit must exist, have data and be of type 0).
// 0x0000000140281AC0
void* sub_0000000140281AC0(Unit_140281AC0* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->pUnitData);
    D2_ASSERT(pUnit->dwUnitType == 0);
    return pUnit->pUnitData;
}
