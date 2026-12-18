// 0x000000014038E7B0  D2Common (CmnAccess.h accessor)
// Sets a monster's name seed (D2MOO D2MonsterDataStrc::wNameSeed), through CmnAccess.h's checked accessor.
#include "D2Assert.h"

struct D2MonsterDataStrc
{
    char _unk0x00[0x18];
    unsigned short wNameSeed;                        // +0x18
    unsigned short nTypeFlag;                        // +0x1A
};

struct D2UnitStrc
{
    char _unk0x00[0x10];
    D2MonsterDataStrc* pMonsterData;                 // +0x10
};

int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0

// 0x000000014038E7B0
void sub_000000014038E7B0_SetNameSeed(D2UnitStrc* pUnit, unsigned short wNameSeed)
{
#line 208 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit && UNITS_GetUnitType(pUnit) == 1);
    if (pUnit && UNITS_GetUnitType(pUnit) == 1)
    {
        D2MonsterDataStrc* pData = pUnit->pMonsterData;
        if (pData)
        {
            pData->wNameSeed = wNameSeed;
        }
    }
}
