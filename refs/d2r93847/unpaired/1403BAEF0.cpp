#include "D2Assert.h"
#include "D2R/Structs.h"

int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0
enum { UNIT_MISSILE = 3 };

// Adapted from D2MOO's classic MISSILE_GetClassId (MIT).
// 0x00000001403BAEF0
int MISSILE_GetClassId(D2UnitStrc* pMissile)
{
#line 435 "D2Common\\src\\Units\\Missile.cpp"
    D2_ASSERT(pMissile && UNITS_GetUnitType(pMissile) == UNIT_MISSILE);

    if (pMissile && UNITS_GetUnitType(pMissile) == UNIT_MISSILE)
        return pMissile->dwClassId;
    return 0;
}

