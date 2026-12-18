#include "D2Assert.h"
struct D2MonsterDataStrc { unsigned char pad0[0x1A]; unsigned short nTypeFlag; };
struct D2UnitStrc { unsigned char pad0[0x10]; D2MonsterDataStrc* pMonsterData; };
int UNITS_GetUnitType(D2UnitStrc*); // 0x000000014034B9D0
static __forceinline unsigned short GetTypeFlags(D2UnitStrc* pUnit)
{
#line 208 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit && UNITS_GetUnitType(pUnit) == 1);
    if (pUnit && UNITS_GetUnitType(pUnit) == 1)
    {
        D2MonsterDataStrc* pData = pUnit->pMonsterData;
        if (pData)
            return pData->nTypeFlag;
    }
    return 0;
}
// 0x000000014038E0E0
bool MONSTERS_HasSpecialType(D2UnitStrc* pUnit, unsigned char bIncludeMinions)
{
    const unsigned short nFlags = GetTypeFlags(pUnit);
    if (nFlags & 0xF)
        return true;
    if (bIncludeMinions && (nFlags & 0x10))
        return true;
    return false;
}
