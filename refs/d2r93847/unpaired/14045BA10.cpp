// 0x000000014045BA10  Source/D2Game/Missiles/MissMode.cpp
// Server missile do function 35 (Iblis-Codex MISSMODE_SrvDo35_RoyalStrikeChaosIce, 1.14d; D2MOO, MIT): every
// dwParam[0] frames the missile reseeds itself from its target x, turns its packed heading a quarter step left or
// right on a coin flip, retargets its path and stores the new seed and heading.
#include "D2Assert.h"

struct D2DynamicPathStrc;

struct D2StaticPathStrc
{
    char _unk0x00[0x10];
    int nX;                                          // +0x10
    int nY;                                          // +0x14
};

struct D2UnitStrc
{
    unsigned int dwUnitType;                         // +0x00
    char _unk0x04[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;             // +0x38
        D2StaticPathStrc* pStaticPath;               // +0x38
    };
};

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SeedStrc
{
    unsigned int nLowSeed;                           // +0x00
    unsigned int nHighSeed;                          // +0x04
};

struct D2MissilesTxt
{
    char _unk0x00[0x5C];
    int dwParam0;                                    // +0x5C
};

int PATH_GetXPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A30
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char*, int);   // 0x0000000140349860
const D2MissilesTxt* DATATBLS_GetMissilesTxtRecord(unsigned int nDataSet, int nId);   // 0x0000000140166040
int MISSILE_GetFramesElapsed(const D2UnitStrc* pMissile);   // 0x00000001403BB0F0
int sub_0000000140463100(D2GameStrc* pGame, D2UnitStrc* pMissile);   // 0x0000000140463100
D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit);   // 0x000000014034A1E0
int sub_00000001403BC0A0(D2UnitStrc* pMissile);   // 0x00000001403BC0A0
void sub_0000000140367110(D2SeedStrc* pSeed, int nSeed);   // 0x0000000140367110
int sub_00000001403BC280(D2UnitStrc* pMissile);   // 0x00000001403BC280
D2DynamicPathStrc* sub_000000014034AE80(D2UnitStrc* pUnit);   // 0x000000014034AE80
void PATH_SetTargetPoint(D2DynamicPathStrc* pPath, int nTargetX, int nTargetY);   // 0x0000000140342A50
void sub_0000000140340E70(D2DynamicPathStrc* pPath, D2UnitStrc* pUnit, int nParam1, int nParam2);   // 0x0000000140340E70
int PATH_GetPrecisionX(const D2SeedStrc* pSeed);   // 0x00000001402EF880
// iblis: differs 0x1402EF880 is a folded "read the first int" body; this caller reaches it as SEED_GetLowSeed(pSeed)
void sub_00000001403BD8A0(D2UnitStrc* pMissile, int nStep);   // 0x00000001403BD8A0
void sub_00000001403BDA20(D2UnitStrc* pMissile, int nValue);   // 0x00000001403BDA20

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    pSeed->nLowSeed = (unsigned int)lSeed;
    return (unsigned int)lSeed;
}

inline int UNITS_GetClientX(const D2UnitStrc* pUnit)
{
#line 1706 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
    switch (static_cast<int>(pUnit->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        return pUnit->pDynamicPath ? PATH_GetXPosition(pUnit->pDynamicPath) : 0;
    }
}

inline int UNITS_GetClientY(const D2UnitStrc* pUnit)
{
#line 1738 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
    switch (static_cast<int>(pUnit->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        return pUnit->pDynamicPath ? PATH_GetYPosition(pUnit->pDynamicPath) : 0;
    }
}

// 0x000000014045BA10
int MISSMODE_SrvDo35_RoyalStrikeChaosIce(D2GameStrc* pGame, D2UnitStrc* pMissile)
{
#line 3038 "D2Game\\src\\Missiles\\MissMode.cpp"
    const D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(pMissile, __FILE__, __LINE__));
    if (!pMissilesTxtRecord)
    {
        return 2;
    }

    const int nUpdateInterval = pMissilesTxtRecord->dwParam0 < 1 ? 1 : pMissilesTxtRecord->dwParam0;
    if (MISSILE_GetFramesElapsed(pMissile) % nUpdateInterval)
    {
        return sub_0000000140463100(pGame, pMissile);
    }

    D2SeedStrc* pSeed = UNITS_GetSeed(pMissile);
    if (!pSeed)
    {
        return 2;
    }

    sub_0000000140367110(pSeed, sub_00000001403BC0A0(pMissile));
    const unsigned int nPackedOffset = sub_00000001403BC280(pMissile);
    const int nPreviousOffsetX = static_cast<short>(nPackedOffset);
    const int nPreviousOffsetY = static_cast<short>(nPackedOffset >> 16);
    int nSignedOffsetX;
    int nSignedOffsetY;
    if (SEED_RollRandomNumber(pSeed) & 1)
    {
        nSignedOffsetX = nPreviousOffsetX;
        nSignedOffsetY = -nPreviousOffsetY;
    }
    else
    {
        nSignedOffsetX = -nPreviousOffsetX;
        nSignedOffsetY = nPreviousOffsetY;
    }

    int nNextOffsetX = (nSignedOffsetY + 4 * nPreviousOffsetX) / 4;
    int nNextOffsetY = (nSignedOffsetX + 4 * nPreviousOffsetY) / 4;
    if (!nNextOffsetX)
    {
        nNextOffsetX = 1;
    }

    if (!nNextOffsetY)
    {
        nNextOffsetY = 1;
    }

    const int nTargetY = nNextOffsetY + UNITS_GetClientY(pMissile);
    const int nX = UNITS_GetClientX(pMissile);
    D2DynamicPathStrc* pPath = sub_000000014034AE80(pMissile);
    PATH_SetTargetPoint(pPath, nNextOffsetX + nX, nTargetY);
    sub_0000000140340E70(sub_000000014034AE80(pMissile), pMissile, 0, 1);
    sub_00000001403BD8A0(pMissile, PATH_GetPrecisionX(pSeed));
    const unsigned short nPackedOffsetX = static_cast<unsigned short>(nNextOffsetX);
    const unsigned short nPackedOffsetY = static_cast<unsigned short>(nNextOffsetY);
    sub_00000001403BDA20(pMissile, nPackedOffsetX + (nPackedOffsetY << 16));
    return sub_0000000140463100(pGame, pMissile);
}
