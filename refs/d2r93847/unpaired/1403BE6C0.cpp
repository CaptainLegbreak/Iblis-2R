#include "D2Assert.h"
struct D2MissileDataStrc { unsigned char pad0000[0x14]; float fRemainingMilliseconds; };
struct D2UnitStrc { unsigned char pad0000[0x10]; D2MissileDataStrc* pMissileData; };
int UNITS_GetUnitType(D2UnitStrc*); // 0x000000014034B9D0
// 0x00000001403BE6C0
void MISSILE_AdvanceElapsedTime(D2UnitStrc* pMissile, int nFrames, float fRate)
{
#line 327 "D2Common\\src\\Units\\Missile.cpp"
    D2_ASSERT(pMissile && UNITS_GetUnitType(pMissile) == 3);
    if (pMissile && UNITS_GetUnitType(pMissile) == 3)
    {
        D2MissileDataStrc* pData = pMissile->pMissileData;
#line 335 "D2Common\\src\\Units\\Missile.cpp"
        D2_ASSERT(pData);
        if (pData)
            pData->fRemainingMilliseconds -= static_cast<float>(nFrames * 40) * fRate;
    }
}
