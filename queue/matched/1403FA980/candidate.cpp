#include "D2Assert.h"
#include <cstring>

extern "C" float ceilf(float);

struct D2SeedStrc { unsigned nLowSeed, nHighSeed; };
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
    char pad44[0x18];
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
    if (!pUnit)
        return nullptr;
    return !(pUnit->secondaryFlags & 0x400) ? nullptr : sub_00000001403772D0(pGame, pUnit->nOwnerType, pUnit->nOwnerId);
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
extern const int g_000000014171C280[];   // 0x000000014171C280
extern const int g_000000014171C5B0[];   // 0x000000014171C5B0

// Fires the missile at the 18 offsets of a ring around the unit, every nStep-th one.
// 0x00000001403FA980
void sub_00000001403FA980(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMissile, int nRange, int nStep)
{
    if (nMissile < 0)
        return;

    const int nX = CLIENTS_GetUnitX(pUnit);
    const int nY = CLIENTS_GetUnitY(pUnit);
    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pUnit);
    const int nSkill = MISSILE_GetSkill(pUnit);
    const int nSkillLevel = MISSILE_GetLevel(pUnit);
    D2MissileStrc params;
    memset(&params, 0, sizeof(params));
    params.dwFlags = 1;
    if (nRange > 0)
    {
        params.dwFlags = 0x8001;
        params.nRange = nRange;
    }
    params.castId = pUnit->dwOwnerGUID;
    params.pOwner = pOwner;
    params.nSkill = nSkill;
    params.nSkillLevel = nSkillLevel;
    params.nMissile = nMissile;
    const int nIncrement = nStep < 1 ? 1 : nStep;
    for (int i = 0; i < 18; i += nIncrement)
    {
        params.nX = nX + g_000000014171C280[i];
        params.nY = nY + g_000000014171C5B0[i];
        Create(pGame, &params);
    }
}
