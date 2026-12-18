#include "D2Assert.h"
struct D2MissileDataStrc { unsigned char pad0000[0x18]; int nElapsedFrameStamp; };
struct D2UnitStrc { unsigned char pad0000[0x10]; D2MissileDataStrc* pMissileData; };
int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0
int MISSILE_GetFramesElapsed(const D2UnitStrc* pMissile); // 0x00000001403BB0F0
// 0x00000001403BE520
int MISSILE_HasElapsedFrameStamp(D2UnitStrc* pMissile)
{
    const int nElapsed = MISSILE_GetFramesElapsed(pMissile);
#line 381 "D2Common\\src\\Units\\Missile.cpp"
    D2_ASSERT(pMissile && UNITS_GetUnitType(pMissile) == 3);
    if (pMissile && UNITS_GetUnitType(pMissile) == 3)
    {
        D2MissileDataStrc* pData = pMissile->pMissileData;
#line 389 "D2Common\\src\\Units\\Missile.cpp"
        D2_ASSERT(pData);
        if (pData)
            return pData->nElapsedFrameStamp == nElapsed;
    }
    return 0;
}
