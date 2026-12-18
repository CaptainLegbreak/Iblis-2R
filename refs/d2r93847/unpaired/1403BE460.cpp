// Adapted from D2MOO's MISSILE_SetHomeType (MIT), with D2R layouts and assertions.
#include "D2Assert.h"

struct D2MissileDataStrc
{
    unsigned char pad0000[0x28];
    int nHomeType;
    int dwHomeGUID;
};

struct D2UnitStrc
{
    unsigned char pad0000[0x10];
    D2MissileDataStrc* pMissileData;
};

enum { UNIT_MISSILE = 3, D2UnitInvalidGUID = -1 };

int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine); // 0x000000014034A330

// 0x00000001403BE460
void MISSILE_SetHomeType(D2UnitStrc* pMissile, D2UnitStrc* pTarget)
{
#line 1721 "D2Common\\src\\Units\\Missile.cpp"
    D2_ASSERT(pMissile && UNITS_GetUnitType(pMissile) == UNIT_MISSILE);
    if (!pMissile || UNITS_GetUnitType(pMissile) != UNIT_MISSILE)
        return;

    D2MissileDataStrc* pMissileData = pMissile->pMissileData;
#line 1729 "D2Common\\src\\Units\\Missile.cpp"
    D2_ASSERT(pMissileData);
    if (!pMissileData)
        return;

    if (pTarget)
    {
        pMissileData->nHomeType = UNITS_GetUnitType(pTarget);
#line 1738 "D2Common\\src\\Units\\Missile.cpp"
        pMissileData->dwHomeGUID = UNITS_GetUnitId(pTarget, __FILE__, __LINE__);
    }
    else
    {
        pMissileData->nHomeType = 0;
        pMissileData->dwHomeGUID = D2UnitInvalidGUID;
    }
}
