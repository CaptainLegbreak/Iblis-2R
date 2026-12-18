// 0x0000000140417910  Source/D2Game/Player/PlrMsgCheats.cpp
// D2R-only (cheats): a monster's +0x30 pointer from its monster data, through CmnAccess.h's checked accessors
// (asserts at lines 290, 297 and 302); null for a unit that is not a monster.
#include "D2Assert.h"

struct D2MonsterDataStrc
{
    char _unk0x00[0x30];
    void* pUnk30;                                    // +0x30
};

struct D2UnitStrc
{
    int dwUnitType;                                  // +0x00
    int dwClassId;                                   // +0x04
    char _unk0x08[0x8];
    D2MonsterDataStrc* pMonsterData;                 // +0x10
};

int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0

inline D2MonsterDataStrc* CMNACCESS_GetMonsterData(D2UnitStrc* pUnit)
{
#line 290 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit && UNITS_GetUnitType(pUnit) == 1);
    if (pUnit && UNITS_GetUnitType(pUnit) == 1)
    {
#line 297 "D2Common\\include\\D2Common\\CmnAccess.h"
        D2_ASSERT(pUnit->pMonsterData);
        return pUnit->pMonsterData;
    }

    return nullptr;
}

inline void* CMNACCESS_GetMonsterUnk30(D2UnitStrc* pUnit)
{
    if (!CMNACCESS_GetMonsterData(pUnit))
    {
        return nullptr;
    }

#line 302 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit->pMonsterData->pUnk30);
    return pUnit->pMonsterData->pUnk30;
}

// 0x0000000140417910
void* sub_0000000140417910(D2UnitStrc* pUnit)
{
    return CMNACCESS_GetMonsterUnk30(pUnit);
}
