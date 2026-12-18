#include "D2Assert.h"

struct D2MonsterDataStrc { unsigned char pad0000[0x6C]; int nField6C; };
struct D2UnitStrc { unsigned char pad0000[0x10]; D2MonsterDataStrc* pMonsterData; };
int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0
// 0x0000000140543810
int MONSTER_GetDataField6C(D2UnitStrc* pUnit)
{
#line 208 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit && UNITS_GetUnitType(pUnit) == 1);
    if (pUnit && UNITS_GetUnitType(pUnit) == 1)
    {
        D2MonsterDataStrc* pData = pUnit->pMonsterData;
        if (pData)
            return pData->nField6C;
    }
    return 0;
}
