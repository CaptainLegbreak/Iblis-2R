// 0x00000001403BF600  Source/D2Common/Units/Missile.cpp
// D2R-only: packs a missile's four wave bytes (Flame Wave, D2R's flamewave and flamewaveunveiling) into its missile
// data +0x3C: the first, the second (at most 15), the third, and the fourth and fifth as two nibbles. Each byte
// through Fog's NarrowCast. The store is the inline missile-data accessor of the verified 0x1403BD8A0.
#include "D2Assert.h"

enum D2C_UnitTypes { UNIT_PLAYER, UNIT_MONSTER, UNIT_OBJECT, UNIT_MISSILE, UNIT_ITEM, UNIT_TILE };

struct D2MissileDataStrc
{
    unsigned char pad[0x3C];
    unsigned int nField3C;                           // +0x3C
};

struct D2UnitStrc
{
    unsigned char pad[0x10];
    D2MissileDataStrc* pMissileData;                 // +0x10
};

struct D2MissileWaveArgs
{
    int nArg0;                                       // +0x00
    unsigned int nArg1;                              // +0x04
    int nArg2;                                       // +0x08
    int nArg3;                                       // +0x0C
    int nArg4;                                       // +0x10
};

union D2MissileWave
{
    unsigned char nBytes[4];
    unsigned int nValue;
};

int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0

template <typename T, typename U>
inline T NarrowCast(U nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<U>(nResult) == nValue && nResult >= 0);
    return nResult;
}

// 0x00000001403BF600
void sub_00000001403BF600(D2UnitStrc* pMissile, const D2MissileWaveArgs* pArgs)
{
#line 1848 "D2Common\\src\\Units\\Missile.cpp"
    D2_ASSERT(pMissile);
    if (!pMissile)
    {
        return;
    }

    D2MissileWave tWave;
    tWave.nBytes[0] = NarrowCast<char>(pArgs->nArg0);
    tWave.nBytes[1] = NarrowCast<char>(pArgs->nArg1 < 15 ? pArgs->nArg1 : 15u);
    tWave.nBytes[2] = NarrowCast<char>(pArgs->nArg2);
    tWave.nBytes[3] = NarrowCast<char>(((pArgs->nArg3 & 0xF) << 4) | (pArgs->nArg4 & 0xF));

    const unsigned int nWave = tWave.nValue;
#line 3368 "D2Common\\src\\Units\\Missile.cpp"
    D2_ASSERT(pMissile && UNITS_GetUnitType(pMissile) == UNIT_MISSILE);
    if (pMissile && UNITS_GetUnitType(pMissile) == UNIT_MISSILE)
    {
        D2MissileDataStrc* pData = pMissile->pMissileData;
#line 3376 "D2Common\\src\\Units\\Missile.cpp"
        D2_ASSERT(pData);
        if (pData)
        {
            pData->nField3C = nWave;
        }
    }
}
