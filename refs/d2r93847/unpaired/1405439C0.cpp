#include "D2Assert.h"
struct D2MonsterDataStrc
{
    unsigned char pad[0x70];
    unsigned short nFlags;
};
struct D2UnitStrc
{
    unsigned char pad[0x10];
    D2MonsterDataStrc* pMonsterData;
};
int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0
// 0x00000001405439C0
int sub_00000001405439C0(D2UnitStrc* pUnit, unsigned short nMask)
{
#line 208 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit && UNITS_GetUnitType(pUnit) == 1);
    if (pUnit && UNITS_GetUnitType(pUnit) == 1)
    {
        D2MonsterDataStrc* pData = pUnit->pMonsterData;
        if (pData && (pData->nFlags & nMask))
        {
            return 1;
        }
    }
    return 0;
}
