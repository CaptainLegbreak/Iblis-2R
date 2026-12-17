#include "D2Assert.h"
#include "D2R/Structs.h"
extern "C" void* memcpy(void*, const void*, decltype(sizeof(0)));
#pragma intrinsic(memcpy)

int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0
enum { UNIT_MISSILE = 3 };

// 0x00000001403BB080
int MISSILE_GetDataField1C(D2UnitStrc* pMissile)
{
#line 84 "D2Common\\src\\Units\\Missile.cpp"
    D2_ASSERT(pMissile && UNITS_GetUnitType(pMissile) == UNIT_MISSILE);
    if (pMissile && UNITS_GetUnitType(pMissile) == UNIT_MISSILE)
    {
        const D2MissileDataStrc* pData = pMissile->pMissileData;
#line 92 "D2Common\\src\\Units\\Missile.cpp"
        D2_ASSERT(pData);
        if (pData)
        {
            int nValue;
            memcpy(&nValue, pData->_unk0x00 + 0x1C, sizeof(nValue));
            return nValue;
        }
    }
    return 0;
}

