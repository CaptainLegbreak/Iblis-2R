#include "D2Assert.h"
// Uses a unit's skill (UseSkill) at a random spot within nRadius of it: each coordinate is the unit's own plus a roll in
// [0, 2*nRadius) from the unit's seed, minus nRadius.
struct D2DynamicPathStrc { unsigned short wOffsetX,wPosX,wOffsetY,wPosY; };

enum D2C_UnitTypes
{
    UNIT_PLAYER = 0,
    UNIT_MONSTER = 1,
    UNIT_OBJECT = 2,
    UNIT_MISSILE = 3,
    UNIT_ITEM = 4,
    UNIT_TILE = 5,
};

struct D2CoordStrc
{
    int nX;
    int nY;
};

struct D2StaticPathStrc
{
    void* pRoom;                                       // +0x00
    int nTargetX;                                      // +0x08
    int nTargetY;                                      // +0x0C
    D2CoordStrc tGameCoords;                           // +0x10
};

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};

struct Game;
struct D2UnitStrc
{
    int dwUnitType;                                    // +0x00
    unsigned char pad0004[0x28 - 0x04];
    D2SeedStrc pSeed;                                  // +0x28
    unsigned char pad0030[0x38 - 0x30];
    union
    {
        D2DynamicPathStrc* pDynamicPath;               // +0x38
        D2StaticPathStrc* pStaticPath;                 // +0x38
    };
    unsigned char pad0040[0xD8 - 0x40];
    Game* pUnkD8;                                      // +0xD8
};

inline int PATH_GetXPosition(D2DynamicPathStrc* hPath) {return hPath->wPosX;}
inline int PATH_GetYPosition(D2DynamicPathStrc* hPath) {return hPath->wPosY;}

static __forceinline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->tGameCoords.nX;
    default:
        if (pUnit->pDynamicPath)
            return PATH_GetXPosition(pUnit->pDynamicPath);
        return 0;
    }
}
static __forceinline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->tGameCoords.nY;
    default:
        if (pUnit->pDynamicPath)
            return PATH_GetYPosition(pUnit->pDynamicPath);
        return 0;
    }
}

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    const unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = (unsigned int)lSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    return (unsigned int)lSeed;
}
inline unsigned int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return SEED_RollRandomNumber(pSeed) % nMax;
    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}

int UseSkill(Game* pGame, D2UnitStrc* pUnit, unsigned char nMode, int nSkillId, D2UnitStrc* pTarget, int nX, int nY, unsigned char bFlag);   // 0x000000014042C430
// iblis: differs the unit is D2UnitStrc in this unit (Unit in the tree), the same pointer

// 0x000000014042D9E0
int sub_000000014042D9E0(D2UnitStrc* pUnit, int nRadius, int nSkillId, int nMode)
{
    D2_ASSERT(pUnit);
    const int nUnitX = UNITS_GetXPosition(pUnit);
    const int nX = SEED_RollLimitedRandomNumber(&pUnit->pSeed, 2 * nRadius) - nRadius + nUnitX;
    const int nUnitY = UNITS_GetYPosition(pUnit);
    const int nY = SEED_RollLimitedRandomNumber(&pUnit->pSeed, 2 * nRadius) - nRadius + nUnitY;
    return UseSkill(pUnit->pUnkD8, pUnit, (unsigned char)nMode, nSkillId, nullptr, nX, nY, 0);
}
