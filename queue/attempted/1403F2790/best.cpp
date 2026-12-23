#include "D2Assert.h"
#include <cstring>

extern "C" float ceilf(float);

struct D2SeedStrc { unsigned nLow, nHigh; };
struct D2CoordStrc { int nX, nY; };
struct D2DynamicPathStrc { unsigned short wPad0, wX, wPad4, wY; };
struct D2StaticPathStrc { char pad00[0x10]; D2CoordStrc tCoord; };
struct D2MissileDataStrc { char pad00[0xC]; short nSkill, nSkillLevel, nTotalFrames, nPad12; float fMilliseconds; };
struct D2ActiveRoomStrc;
struct D2UnitStrc
{
    int dwUnitType, dwClassId;
    unsigned dwUnitId;
    int dwAnimMode;
    D2MissileDataStrc* pMissileData;
    char pad18[0x10];
    D2SeedStrc pSeed;
    char pad30[8];
    union { D2DynamicPathStrc* pDynamicPath; D2StaticPathStrc* pStaticPath; };
    char pad40[0xA8];
    int dwOwnerType, dwOwnerGUID;
    char padF0[0x34];
    unsigned dwFlags, dwFlagEx;
    int nCastId;
};
struct D2GameStrc { char pad00[0x106]; unsigned char nVersion; };
struct D2MissileStrc
{
    unsigned dwFlags;
    D2UnitStrc* pOwner;
    D2UnitStrc* pOrigin;
    D2UnitStrc* pTarget;
    int nMissile, nX, nY, nTargetX, nTargetY, nGfxArg, nVelocity, nSkill, nSkillLevel;
    char pad44[0x24];
    int nCastId;
    char pad6C[4];
    int nInitializer;
    char pad74[0x24];
};

D2UnitStrc* sub_00000001403772D0(D2GameStrc* pGame, int nType, int nGUID);   // 0x00000001403772D0

__forceinline int MISSILE_GetSkill(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 3)
    {
        D2MissileDataStrc* pData = pUnit->pMissileData;
        if (!pData)
            return 0;
        return pData->nSkill;
    }
    return 0;
}

__forceinline int MISSILE_GetLevel(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 3)
    {
        D2MissileDataStrc* pData = pUnit->pMissileData;
        if (!pData)
            return 0;
        return pData->nSkillLevel;
    }
    return 0;
}

__forceinline int MISSILE_GetRemainingFrames(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 3)
    {
        D2MissileDataStrc* pData = pUnit->pMissileData;
        if (!pData)
            return 0;
        return pData->nTotalFrames - (int)ceilf(pData->fMilliseconds / 40.0f);
    }
    return 0;
}

__forceinline D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!pUnit || !(pUnit->dwFlagEx & 0x400))
        return nullptr;
    return sub_00000001403772D0(pGame, pUnit->dwOwnerType, pUnit->dwOwnerGUID);
}

__forceinline int CLIENTS_GetUnitX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->tCoord.nX;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wX;
        return 0;
    }
}

__forceinline int CLIENTS_GetUnitY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->tCoord.nY;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wY;
        return 0;
    }
}

__forceinline void SEED_InitSeed(D2SeedStrc* pSeed, int nSeed)
{
    pSeed->nLow = nSeed;
    pSeed->nHigh = 666;
}

__forceinline unsigned long long SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long nValue = pSeed->nHigh + 0x6AC690C5ull * pSeed->nLow;
    pSeed->nHigh = (unsigned)(nValue >> 32);
    pSeed->nLow = (unsigned)nValue;
    return nValue;
}

__forceinline unsigned ITEMS_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;

    if ((nMax - 1) & nMax)
        return (unsigned)SEED_RollRandomNumber(pSeed) % nMax;

    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
unsigned short sub_00000001402AB0A0(D2ActiveRoomStrc* pRoom, int nX, int nY, int nMask);   // 0x00000001402AB0A0
D2UnitStrc* Create(D2GameStrc* pGame, D2MissileStrc* pParams);   // 0x0000000140407790

// MISSMODE_CreateMissileWithCollisionCheck (Iblis-Codex 0x005A9820, Source/D2Game/MISSILES/MissMode.cpp).
// 0x00000001403F2790
D2UnitStrc* sub_00000001403F2790(D2GameStrc* pGame, D2UnitStrc* pMissile, int nRange, int nRate, int nMissileId, int nMask)
{
    D2MissileStrc params;
    if (!nRate)
        return nullptr;
    if (MISSILE_GetRemainingFrames(pMissile) % nRate)
        return nullptr;
    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
    if (!pOwner)
        return nullptr;
    if (!UNITS_GetRoom(pMissile))
        return nullptr;
    D2SeedStrc* pSeed = &pMissile->pSeed;
    int nSeed = CLIENTS_GetUnitX(pMissile);
    nSeed += MISSILE_GetRemainingFrames(pMissile);
    SEED_InitSeed(pSeed, nSeed);
    memset(&params, 0, sizeof(params));
    params.dwFlags = 3;
    params.pOwner = pOwner;
    params.nSkill = MISSILE_GetSkill(pMissile);
    params.nSkillLevel = MISSILE_GetLevel(pMissile);
    params.nCastId = pMissile->nCastId;
    params.nMissile = nMissileId;
    --nRange;
    int nSpan = 2 * nRange;
    int nXOffset = ITEMS_RollLimitedRandomNumber(pSeed, nSpan) - nRange;
    int nYOffset = ITEMS_RollLimitedRandomNumber(pSeed, nSpan) - nRange;
    params.nX = CLIENTS_GetUnitX(pMissile) + nXOffset;
    params.nY = CLIENTS_GetUnitY(pMissile) + nYOffset;
    if (sub_00000001402AB0A0(UNITS_GetRoom(pMissile), params.nX, params.nY, nMask))
        return nullptr;
    return Create(pGame, &params);
}
