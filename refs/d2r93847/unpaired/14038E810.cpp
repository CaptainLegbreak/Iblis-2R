#include "D2Assert.h"
struct D2MonsterDataStrc { unsigned char pad0[0x18]; unsigned short wNameSeed; unsigned short nTypeFlag; unsigned char pad1c[4]; unsigned char aUniqueModifiers[9]; unsigned char pad29; unsigned short nUniqueRecord; };
struct D2UnitStrc { unsigned char pad0[0x10]; D2MonsterDataStrc* pMonsterData; };
int UNITS_GetUnitType(D2UnitStrc*); // 0x000000014034B9D0
// 0x000000014038E810
void MONSTERS_SetUniqueRecordId(D2UnitStrc* pUnit, unsigned short nId)
{
#line 208 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit && UNITS_GetUnitType(pUnit) == 1);
    if (pUnit && UNITS_GetUnitType(pUnit) == 1)
    {
        D2MonsterDataStrc* pData = pUnit->pMonsterData;
        if (pData)
            pData->nUniqueRecord = nId;
    }
}
