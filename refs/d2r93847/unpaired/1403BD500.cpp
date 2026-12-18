#include "D2Assert.h"

enum D2C_UnitTypes { UNIT_PLAYER, UNIT_MONSTER, UNIT_OBJECT, UNIT_MISSILE, UNIT_ITEM, UNIT_TILE };
struct D2MissileDataStrc
{
    unsigned char pad[0x8];
    short nProjectileField;
};
struct D2UnitStrc
{
    unsigned char pad[0x10];
    D2MissileDataStrc* pMissileData;
};

int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0

// 0x00000001403BD500
void sub_00000001403BD500(D2UnitStrc* pMissile, int nValue)
{
#line 3385 "D2Common\\src\\Units\\Missile.cpp"
    D2_ASSERT(pMissile && UNITS_GetUnitType(pMissile) == UNIT_MISSILE);
    if (pMissile && UNITS_GetUnitType(pMissile) == UNIT_MISSILE)
    {
        D2MissileDataStrc* pData = pMissile->pMissileData;
#line 3393 "D2Common\\src\\Units\\Missile.cpp"
        D2_ASSERT(pData);
        if (pData)
        {
            pData->nProjectileField = static_cast<short>(nValue);
        }
    }
}
