#include "D2Assert.h"

struct D2PlayerDataStrc
{
    char unk0x00[0xA0];
    int nValueA0;                           // 0xA0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x10 - 0x04];
    D2PlayerDataStrc* pPlayerData;          // 0x10
};

// Returns the value at +0xA0 of a player unit's player data, halting when the unit is missing, not a player or has no player data.
// 0x000000014030FD90
int sub_000000014030FD90(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType == 0);
    D2_ASSERT(pUnit->pPlayerData);
    return pUnit->pPlayerData->nValueA0;
}
