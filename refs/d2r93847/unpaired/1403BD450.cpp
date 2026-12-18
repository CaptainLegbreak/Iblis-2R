#include "D2Assert.h"

enum D2C_UnitTypes { UNIT_PLAYER, UNIT_MONSTER, UNIT_OBJECT, UNIT_MISSILE, UNIT_ITEM, UNIT_TILE };
struct D2MissileDataStrc
{
    unsigned char pad[0x14];
    float fTimeRemaining;
};
struct D2UnitStrc
{
    unsigned char pad[0x10];
    D2MissileDataStrc* pMissileData;
};

int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0

// 0x00000001403BD450
void sub_00000001403BD450(D2UnitStrc* pMissile, int nFrames)
{
#line 279 "D2Common\\src\\Units\\Missile.cpp"
    D2_ASSERT(pMissile && UNITS_GetUnitType(pMissile) == UNIT_MISSILE);
    if (pMissile && UNITS_GetUnitType(pMissile) == UNIT_MISSILE)
    {
        D2MissileDataStrc* pData = pMissile->pMissileData;
#line 287 "D2Common\\src\\Units\\Missile.cpp"
        D2_ASSERT(pData);
        if (pData)
        {
#line 293 "D2Common\\src\\Units\\Missile.cpp"
            D2_ASSERT(nFrames >= -32768 && nFrames <= 32767);
            pData->fTimeRemaining = static_cast<float>(nFrames * 40);
        }
    }
}
