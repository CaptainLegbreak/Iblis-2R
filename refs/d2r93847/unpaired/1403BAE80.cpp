#include "D2Assert.h"
#include "D2R/Structs.h"
extern "C" void* memcpy(void*, const void*, decltype(sizeof(0)));
#pragma intrinsic(memcpy)

int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0
enum { UNIT_MISSILE = 3 };

// 0x00000001403BAE80
int MISSILE_GetDataField0A(D2UnitStrc* pMissile)
{
#line 701 "D2Common\\src\\Units\\Missile.cpp"
    D2_ASSERT(pMissile && UNITS_GetUnitType(pMissile) == UNIT_MISSILE);
    if (pMissile && UNITS_GetUnitType(pMissile) == UNIT_MISSILE)
    {
        const D2MissileDataStrc* pData = pMissile->pMissileData;
#line 709 "D2Common\\src\\Units\\Missile.cpp"
        D2_ASSERT(pData);
        if (pData)
        {
            short nValue;
            memcpy(&nValue, pData->_unk0x00 + 0x0A, sizeof(nValue));
            return nValue;
        }
    }
    return 0;
}

