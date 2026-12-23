#include "D2Assert.h"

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

struct D2GfxMotionStrc
{
    unsigned int dwFlags;                   // 0x00
};

struct D2UnitGfxDataStrc
{
    char _unk0x00[0x448];
    D2GfxMotionStrc* pMotion;               // 0x448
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
    char _unk0x40[0x78 - 0x40];
    D2UnitGfxDataStrc* p78Holder;            // 0x78
    char _unk0x80[0x128 - 0x80];
    unsigned int secondaryFlags;                  // 0x128
};

struct D2ClientGame_141E11688
{
    char _unk0x00[0x68];
    int nSkillUseCounter;                   // 0x68
};

extern D2ClientGame_141E11688* g_0000000141E11688;   // 0x0000000141E11688
// iblis: differs the same object, seen through the types this unit names
extern const int g_000000014171B350[5];   // 0x000000014171B350
D2UnitStrc* sub_0000000140132740(D2UnitStrc* pUnit, int nMissile, int nX, int nY, int nSkill, int nLevel, int nCastId, int nArg8, int nArg9);   // 0x0000000140132740
void sub_0000000140281150(D2UnitStrc* pUnit, D2UnitStrc* pOwner);   // 0x0000000140281150
// iblis: differs the same object, seen through the types this unit names
void PARTICLE_ResetGfxMotion(D2UnitStrc* pUnit);   // 0x00000001400C9BA0
// iblis: differs the same object, seen through the types this unit names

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

inline unsigned int CLIENT_GetNextCastId()
{
    // non-original: the pointer in a class of its own decides where it is loaded
    struct
    {
        D2ClientGame_141E11688* p;
    } tGame;
    tGame.p = g_0000000141E11688;
    if (!tGame.p)
    {
        return 0xFFFFFFFF;
    }
    const int nCastId = tGame.p->nSkillUseCounter == 0x7FFFFFFE ? 1 : tGame.p->nSkillUseCounter + 1;
    tGame.p->nSkillUseCounter = nCastId;
    return nCastId;
}

inline D2UnitGfxDataStrc* CUNIT_GetGfxData(D2UnitStrc* pUnit)
{
    if (!pUnit)
    {
        return nullptr;
    }
    return pUnit->p78Holder;
}

inline D2GfxMotionStrc* GFX_GetGfxMotion(D2UnitStrc* pUnit)
{
    D2UnitGfxDataStrc* pGfx = CUNIT_GetGfxData(pUnit);
    if (pGfx)
    {
        return pGfx->pMotion;
    }
    return nullptr;
}

inline void GFXUTIL_SetMotionFlag10(D2UnitStrc* pUnit, int bSet)
{
    D2GfxMotionStrc* pMotion = GFX_GetGfxMotion(pUnit);
    if (pMotion)
    {
        if (bSet)
        {
            pMotion->dwFlags |= 0x10;
        }
        else
        {
            pMotion->dwFlags &= ~0x10;
        }
    }
}

// Casts one of five curses, chosen at random, where the unit stands.
// After Iblis-Codex's MONSTER_CastRandomCurse.
// 0x00000001400CDC60
void MONSTER_CastRandomCurse(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    const int nIndex = SEED_RollRandomNumber(&pUnit->pSeed) % 5;
    D2_ASSERT(nIndex < 5);
    const int nMissile = g_000000014171B350[nIndex];
    D2UnitStrc* pMissile = sub_0000000140132740(pUnit, nMissile, UNITS_GetXPosition(pUnit), UNITS_GetYPosition(pUnit), 0, 1, CLIENT_GetNextCastId(), 0, 0);
    if (pMissile)
    {
        sub_0000000140281150(pMissile, pUnit);
        sub_0000000140281150(pUnit, pMissile);
        PARTICLE_ResetGfxMotion(pMissile);
        GFXUTIL_SetMotionFlag10(pMissile, 1);
        pMissile->secondaryFlags |= 0x40000;
    }
}
