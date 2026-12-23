#include "D2Assert.h"
#include <cstring>

extern "C" float ceilf(float);

struct D2SeedStrc { unsigned nLowSeed, nHighSeed; };
struct D2CoordStrc { int nX, nY; };
struct D2DynamicPathStrc { unsigned short wPad0, wX, wPad4, wY; char pad08[0x40]; unsigned dwFlags; };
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
    int nOwnerType, nOwnerId;
    char padF0[0x34];
    unsigned dwFlagEx, secondaryFlags;
    int dwOwnerGUID;
};
struct D2GameStrc { char pad00[0x106]; unsigned char nVersion; };
struct D2MissileStrc
{
    unsigned dwFlags;
    D2UnitStrc* pOwner;
    D2UnitStrc* pOrigin;
    D2UnitStrc* pTarget;
    int nMissile, nX, nY, nTargetX, nTargetY, nGfxArg, nVelocity, nSkill, nSkillLevel;
    int nLoops;
    char pad48[0x14];
    int nRange;
    char pad60[8];
    int castId;
    char pad6C[4];
    int nInitializer;
    char pad74[0x24];
};

D2UnitStrc* sub_00000001403772D0(D2GameStrc* pGame, int nType, int nGUID);   // 0x00000001403772D0

__forceinline int MISSILE_GetSkill(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return 0;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
        return 0;
    return pData->nSkill;
}

__forceinline int MISSILE_GetLevel(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return 0;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
        return 0;
    return pData->nSkillLevel;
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
    if (!pUnit || !(pUnit->secondaryFlags & 0x400))
        return nullptr;
    return sub_00000001403772D0(pGame, pUnit->nOwnerType, pUnit->nOwnerId);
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
    pSeed->nLowSeed = nSeed;
    pSeed->nHighSeed = 666;
}

__forceinline unsigned long long SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long nValue = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nHighSeed = (unsigned)(nValue >> 32);
    pSeed->nLowSeed = (unsigned)nValue;
    return nValue;
}

__forceinline unsigned ITEMS_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;

    if (((unsigned)nMax - 1) & (unsigned)nMax)
        return (unsigned)SEED_RollRandomNumber(pSeed) % nMax;

    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}

D2UnitStrc* Create(D2GameStrc* pGame, D2MissileStrc* pParams);   // 0x0000000140407790

__forceinline D2DynamicPathStrc* UNITS_GetDynamicPath(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pDynamicPath;
}

__forceinline int PATH_HasEnteredNewSubtile(D2DynamicPathStrc* pPath)
{
    if (!pPath)
        return 0;
    return pPath->dwFlags & 8;
}

// 0x00000001403F1C10
void sub_00000001403F1C10(D2GameStrc* pGame, D2UnitStrc* pMissile, int nMissile, int nUnused, int nLoops)
{
    if (!PATH_HasEnteredNewSubtile(UNITS_GetDynamicPath(pMissile)))
        return;

    D2MissileStrc params = {};
    params.dwFlags = 5;
    if (nLoops > 0)
    {
        params.nLoops = nLoops;
        params.dwFlags = 0xD;
    }
    params.pOwner = SUNIT_GetOwner(pGame, pMissile);
    if (!params.pOwner)
        return;

    params.pOrigin = pMissile;
    params.nMissile = nMissile;
    params.nX = CLIENTS_GetUnitX(pMissile);
    params.nY = CLIENTS_GetUnitY(pMissile);
    params.nSkill = MISSILE_GetSkill(pMissile);
    params.nSkillLevel = MISSILE_GetLevel(pMissile);
    params.castId = pMissile->dwOwnerGUID;
    params.nLoops = 2 * params.nSkillLevel - 2;
    Create(pGame, &params);
}
