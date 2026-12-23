#include "D2Assert.h"

struct D2GameStrc;

enum D2C_UnitTypes
{
    UNIT_PLAYER = 0,
    UNIT_MONSTER = 1,
    UNIT_OBJECT = 2,
    UNIT_MISSILE = 3,
    UNIT_ITEM = 4,
    UNIT_TILE = 5,
};

struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
};

struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};

struct D2StaticPathStrc
{
    char _unk0x00[0x10];
    D2CoordStrc tGameCoords;                // 0x10
};

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char _unk0x04[0x28 - 0x04];
    D2SeedStrc pSeed;                       // 0x28
    char _unk0x30[0x38 - 0x30];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;      // 0x38
    };
};


// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
inline int PATH_GetXPosition(D2DynamicPathStrc* pPath)
{
    D2_ASSERT(pPath);
    return pPath->wPosX;
}

inline int PATH_GetYPosition(D2DynamicPathStrc* pPath)
{
    D2_ASSERT(pPath);
    return pPath->wPosY;
}

inline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->tGameCoords.nX;
    default:
        if (pUnit->pDynamicPath)
        {
            return PATH_GetXPosition(pUnit->pDynamicPath);
        }
        return 0;
    }
}

inline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->tGameCoords.nY;
    default:
        if (pUnit->pDynamicPath)
        {
            return PATH_GetYPosition(pUnit->pDynamicPath);
        }
        return 0;
    }
}

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = (unsigned long long)pSeed->nHighSeed + (unsigned long long)pSeed->nLowSeed * 0x6AC690C5;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    pSeed->nLowSeed = (unsigned int)lSeed;
    return (unsigned int)lSeed;
}

inline unsigned int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
    {
        return 0;
    }
    if ((nMax - 1) & nMax)
    {
        return SEED_RollRandomNumber(pSeed) % nMax;
    }
    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}

struct ModeChange
{
    int nSlot;                              // 0x00
    int nValue;                             // 0x04
    D2UnitStrc* pUnit;                      // 0x08
    int unk0x10;
    int unk0x14;
    int nX;                                 // 0x18
    int y;                                  // 0x1C
    int unk0x20;
    int unk0x24;
    int unk0x28;
    int unk0x2C;
};
void sub_00000001403E5120(D2UnitStrc* pUnit, int nSlot, ModeChange* pState);   // 0x00000001403E5120
void sub_00000001403E4A40(D2GameStrc* pGame, ModeChange* pChange, int nArg3);   // 0x00000001403E4A40

inline void UNITS_ClearPathFlag(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit->dwUnitType != UNIT_TILE);
    char* pPath = (char*)pUnit->pDynamicPath;
    if (pPath)
        pPath[0xBF] = 0;
}

// Sends a unit running to a random point at nMaxDistance from where it stands.
// 0x000000014042D080
void sub_000000014042D080(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned char nMaxDistance)
{
    int nTargetX = UNITS_GetXPosition(pUnit);
    int nTargetY = UNITS_GetYPosition(pUnit);
    D2SeedStrc* pSeed = &pUnit->pSeed;
    int nOffsetX;
    int nOffsetY;
    if (SEED_RollRandomNumber(pSeed) & 1)
    {
        nOffsetX = nMaxDistance;
        nOffsetY = SEED_RollLimitedRandomNumber(pSeed, nMaxDistance);
    }
    else
    {
        nOffsetX = SEED_RollLimitedRandomNumber(pSeed, nMaxDistance);
        nOffsetY = nMaxDistance;
    }

    if (SEED_RollRandomNumber(pSeed) & 1)
    {
        nOffsetX = -nOffsetX;
    }
    if (SEED_RollRandomNumber(pSeed) & 1)
    {
        nOffsetY = -nOffsetY;
    }
    nTargetX += nOffsetX;
    nTargetY += nOffsetY;
    UNITS_ClearPathFlag(pUnit);
    ModeChange tChange;
    sub_00000001403E5120(pUnit, 2, &tChange);
    tChange.nX = nTargetX;
    tChange.y = nTargetY;
    sub_00000001403E4A40(pGame, &tChange, 1);
}
