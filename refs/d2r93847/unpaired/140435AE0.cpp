// Adapted from SKILLS_CreateMissileRing in D2MOO (MIT), for the x64 missile layout and configurable ring count.
#include "D2Assert.h"
extern "C" unsigned char _BitScanReverse(unsigned long*, unsigned long);
#pragma intrinsic(_BitScanReverse)

struct D2GameStrc;
struct D2DynamicPathStrc;
struct D2StaticPathStrc
{
    unsigned char pad0000[0x10];
    int nX;
    int nY;
};

struct D2UnitStrc
{
    unsigned int dwUnitType;
    unsigned char pad0004[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;
        D2StaticPathStrc* pStaticPath;
    };
};

struct D2MissileStrc
{
    unsigned int dwFlags;
    D2UnitStrc* pOwner;
    D2UnitStrc* pOrigin;
    D2UnitStrc* pTarget;
    int nMissile;
    int nX;
    int nY;
    int nTargetX;
    int nTargetY;
    int nGfxArg;
    int nVelocity;
    int nSkill;
    int nSkillLevel;
    unsigned char pad0044[0x24];
    int nCastId;
    unsigned char pad006c[0x2c];
};

extern const int gRingX[64]; // 0x0000000141D19840
extern const int gRingY[64]; // 0x0000000141D19940
int PATH_GetXPosition(D2DynamicPathStrc*); // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc*); // 0x0000000140341A30
D2UnitStrc* sub_00000001405371A0(D2GameStrc*, D2MissileStrc*); // 0x00000001405371A0

static __forceinline unsigned int RoundRingCount(unsigned int nCount)
{
    if ((nCount & (nCount - 1)) == 0)
        return nCount;
    unsigned long nHighBit;
    _BitScanReverse(&nHighBit, nCount | 1);
    return 1u << (nHighBit + 1);
}

// 0x0000000140435AE0
void sub_0000000140435AE0(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pOrigin, int nCount,
    int nMissile, int nSkill, int nSkillLevel, int nCastId, int nVelocity)
{
    D2MissileStrc tParams{};
    tParams.dwFlags = 3;
#line 1706 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pOrigin);
    int nX;
    switch (static_cast<int>(pOrigin->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        nX = pOrigin->pStaticPath->nX;
        break;
    default:
        nX = pOrigin->pDynamicPath ? PATH_GetXPosition(pOrigin->pDynamicPath) : 0;
        break;
    }
    tParams.nX = nX;

    int nY;
    switch (pOrigin->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        nY = pOrigin->pStaticPath->nY;
        break;
    default:
        nY = pOrigin->pDynamicPath ? PATH_GetYPosition(pOrigin->pDynamicPath) : 0;
        break;
    }
    tParams.nY = nY;

    tParams.nMissile = nMissile;
    tParams.nSkill = nSkill;
    tParams.nSkillLevel = nSkillLevel;
    tParams.nCastId = nCastId;
    tParams.pOwner = pOwner;

    if (nVelocity)
    {
        tParams.dwFlags |= 4;
        tParams.nVelocity = nVelocity;
    }

    if (nCount & (nCount - 1))
        nCount = static_cast<int>(RoundRingCount(static_cast<unsigned int>(nCount)));
    const int nLower = nCount > 1 ? nCount : 1;
    const int nBoundedCount = nLower < 64 ? nLower : 64;

    const int nStride = 64 / nBoundedCount;
    for (int i = 0; i < 64; i += nStride)
    {
        tParams.nTargetX = gRingX[i];
        tParams.nTargetY = gRingY[i];
        sub_00000001405371A0(pGame, &tParams);
    }
}
