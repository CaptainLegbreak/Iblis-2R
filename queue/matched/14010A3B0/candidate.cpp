// iblis: std:c++17
#include "D2Assert.h"

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2MissileDataStrc
{
    char unk0x00[0x0C];
    short nSkill;                           // 0x0C
    short nSkillLevel;                           // 0x0E
};
struct D2DynamicPathStrc
{
    char unk0x00[0x48];
    unsigned int dwFlags;                   // 0x48
    char unk0x4C[0x34];
    float fUnitSize;                      // 0x80
    float fNewDirection;                   // 0x84
};
struct Unit
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char unk0x008[0x08];
    D2MissileDataStrc* pMissileData;        // 0x010
    char unk0x018[0x10];
    D2SeedStrc pSeed;                       // 0x028
    char unk0x030[0x08];
    D2DynamicPathStrc* pDynamicPath;        // 0x038
    char unk0x040[0xEC];
    int nTargetIndex;                            // 0x12C
};
Unit* sub_0000000140111270(Unit* pOwner, int nMissileId, int nX, int nY, int nSkillId, int nSkillLevel, int nTargetIndex, int, int);   // 0x0000000140111270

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
    if (nMax & (nMax - 1))
        return SEED_RollRandomNumber(pSeed) % nMax;
    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}

inline D2SeedStrc* UNITS_GetSeed(Unit* pUnit)
{
    D2_ASSERT(pUnit);
    return &pUnit->pSeed;
}

inline int UNITS_GetClassId(Unit* pUnit)
{
    return pUnit->dwClassId;
}

inline int MISSILE_GetSkill(Unit* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 3)
    {
        D2MissileDataStrc* pMissileData = pUnit->pMissileData;
        if (!pMissileData)
            return 0;
        return pMissileData->nSkill;
    }
    return 0;
}

inline int MISSILE_GetLevel(Unit* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 3)
    {
        D2MissileDataStrc* pMissileData = pUnit->pMissileData;
        if (!pMissileData)
            return 0;
        return pMissileData->nSkillLevel;
    }
    return 0;
}

inline D2DynamicPathStrc* UNITS_GetDynamicPath(Unit* pUnit)
{
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pDynamicPath;
}

inline float PATH_GetDirection(D2DynamicPathStrc* pPath)
{
    if (!pPath)
        return 0.0f;
    return pPath->fUnitSize;
}

inline void PATH_SetDirection(D2DynamicPathStrc* pPath, unsigned char nDirection)
{
    if (!pPath)
        return;
    const float fUnitSize = (float)(nDirection & 0x3F);
    pPath->fUnitSize = fUnitSize;
    pPath->fNewDirection = fUnitSize;
}

inline void PATH_SetRotates(D2DynamicPathStrc* pPath, int bReset)
{
    if (!pPath)
        return;
    if (bReset)
        pPath->dwFlags &= ~0x40u;
    else
        pPath->dwFlags |= 0x40u;
}

// Half of the time, leaves one of two follow-up missiles behind that faces the way the first one flew.
// 0x000000014010A3B0
int sub_000000014010A3B0(Unit* pMissile, Unit* pTarget)
{
    D2SeedStrc* pSeed = UNITS_GetSeed(pMissile);
    if ((int)SEED_RollLimitedRandomNumber(pSeed, 2) > 0)
        return 1;
    const int nClassId = UNITS_GetClassId(pMissile);
    const int nMissileId = nClassId + (int)SEED_RollLimitedRandomNumber(pSeed, 2) + 1;
    const int nTargetIndex = pMissile->nTargetIndex;
    const int nSkillLevel = MISSILE_GetLevel(pMissile);
    const int nSkill = MISSILE_GetSkill(pMissile);
    Unit* pNew = sub_0000000140111270(pMissile, nMissileId, 0, 0, nSkill, nSkillLevel, nTargetIndex, 0, 0);
    if (pNew)
    {
        D2DynamicPathStrc* pPath = UNITS_GetDynamicPath(pMissile);
        D2DynamicPathStrc* pNewPath = UNITS_GetDynamicPath(pNew);
        PATH_SetDirection(pNewPath, (unsigned char)PATH_GetDirection(pPath));
        PATH_SetRotates(pNewPath, 0);
    }
    return 1;
}
