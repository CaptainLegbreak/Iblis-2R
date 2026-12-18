#include "D2Assert.h"
// Local view: the shared projectile-data layout does not yet extend to 0x3C.
struct D2MissileDataStrc
{
    unsigned char pad0[0x3C];
    int nField3C;
};

struct D2UnitStrc
{
    unsigned char pad0[0x10];
    D2MissileDataStrc* pMissileData;
};

int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0
enum { UNIT_MISSILE = 3 };

// 0x00000001403BAF40
int MISSILE_GetDataField3C(D2UnitStrc* pMissile)
{
#line 3347 "D2Common\\src\\Units\\Missile.cpp"
    D2_ASSERT(pMissile && UNITS_GetUnitType(pMissile) == UNIT_MISSILE);
    if (pMissile && UNITS_GetUnitType(pMissile) == UNIT_MISSILE)
    {
        const D2MissileDataStrc* pData = pMissile->pMissileData;
#line 3355 "D2Common\\src\\Units\\Missile.cpp"
        D2_ASSERT(pData);
        if (pData)
        {
            return pData->nField3C;
        }
    }
    return 0;
}

