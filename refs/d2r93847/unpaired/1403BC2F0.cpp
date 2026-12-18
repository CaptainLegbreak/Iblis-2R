#include "D2Assert.h"

enum D2C_UnitTypes { UNIT_PLAYER, UNIT_MONSTER, UNIT_OBJECT, UNIT_MISSILE, UNIT_ITEM, UNIT_TILE };

struct D2MissileDataStrc
{
    unsigned char pad[0x34];
    unsigned char nProjectileField;
};
struct D2UnitStrc
{
    unsigned char pad[0x10];
    D2MissileDataStrc* pMissileData;
};

int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0

// 0x00000001403BC2F0
unsigned char sub_00000001403BC2F0(D2UnitStrc* pMissile)
{
#line 1676 "D2Common\\src\\Units\\Missile.cpp"
    D2_ASSERT(pMissile && UNITS_GetUnitType(pMissile) == UNIT_MISSILE);
    if (pMissile && UNITS_GetUnitType(pMissile) == UNIT_MISSILE)
    {
        D2MissileDataStrc* pData = pMissile->pMissileData;
#line 1684 "D2Common\\src\\Units\\Missile.cpp"
        D2_ASSERT(pData);
        if (pData)
        {
            unsigned char* pField = &pData->nProjectileField;
            if (pField)
            {
                return *pField;
            }
        }
    }
    return 0;
}
