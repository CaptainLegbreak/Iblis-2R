#include "D2Assert.h"
struct D2MonsterDataStrc { unsigned char pad0000[0x1A]; unsigned short nTypeFlag; };
struct D2UnitStrc { unsigned char pad0000[0x10]; D2MonsterDataStrc* pMonsterData; };
int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0
// 0x000000014038E710
void MONSTERS_SetTypeFlag(D2UnitStrc* pUnit, unsigned short nFlag, bool bSet)
{
#line 208 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit && UNITS_GetUnitType(pUnit) == 1);
    if (pUnit && UNITS_GetUnitType(pUnit) == 1)
    {
        D2MonsterDataStrc* pData = pUnit->pMonsterData;
        if (pData)
        {
            unsigned short nOld = pData->nTypeFlag;
            if (bSet)
                pData->nTypeFlag = nOld | nFlag;
            else
                pData->nTypeFlag = nOld & ~nFlag;
        }
    }
}
