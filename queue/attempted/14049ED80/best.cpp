// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};

struct D2UnitStrc;
struct D2DynamicPathStrc
{
    char unk0x00[0x2];
    unsigned short wPosX;                   // 0x02
    char unk0x04[0x2];
    unsigned short wPosY;                   // 0x06
    char unk0x08[0x68];
    D2UnitStrc* pTargetUnit;                // 0x70
};

struct D2UnitStaticPathStrc
{
    char unk0x00[0x10];
    int nX;                                 // 0x10
    int nY;                                 // 0x14
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    char unk0x0C[0x1C];
    D2SeedStrc tSeed;                       // 0x028
    char unk0x30[0x8];
    union
    {
        D2DynamicPathStrc* pDynamicPath;
        D2UnitStaticPathStrc* pStaticPath;
    };                                      // 0x038
};

struct D2GameStrc;
struct D2MonStatsTxt
{
    char unk0x00[0x90];
    short nChance[3];                       // 0x90
    short nDelay[3];                        // 0x96
    short nRange[3];                        // 0x9C
    char unk0xA2[0x122];
    short nSkill1;                          // 0x1C4
    char unk0x1C6[0xE];
    unsigned char nSkill1Mode;              // 0x1D4
};
struct D2AiTickParamStrc
{
    char unk0x00[0x28];
    const D2MonStatsTxt* pRecord;           // 0x28
    char unk0x30[0xC];
    unsigned char nDifficulty;              // 0x3C
};
int UseSkill(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nMode, int nSkill, D2UnitStrc* pTarget, int nX, int nY, unsigned char bFlag);   // 0x000000014042C430
void sub_000000014042C5B0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nDelay);   // 0x000000014042C5B0

inline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosX;
        return 0;
    }
}

inline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosY;
        return 0;
    }
}

inline D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return &pUnit->tSeed;
}

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    const unsigned long long nSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(nSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(nSeed >> 32);
    return static_cast<unsigned int>(nSeed);
}

inline int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return SEED_RollRandomNumber(pSeed) % static_cast<unsigned int>(nMax);
    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}

__forceinline void AITACTICS_UseSkillInRange(D2GameStrc* pGame, D2UnitStrc* pUnit, const unsigned char& nMode, const short& nSkill, D2UnitStrc* pCenter, const short& nRange)
{
    D2SeedStrc* pSeed = UNITS_GetSeed(pUnit);
    const int nX = UNITS_GetXPosition(pCenter) + SEED_RollLimitedRandomNumber(pSeed, 2 * nRange) - nRange;
    const int nY = UNITS_GetYPosition(pCenter) + SEED_RollLimitedRandomNumber(pSeed, 2 * nRange) - nRange;
    UseSkill(pGame, pUnit, nMode, nSkill, nullptr, nX, nY, 0);
}

// AI of a monster that casts its first skill at a random place around itself.
// 0x000000014049ED80
void sub_000000014049ED80(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    const D2MonStatsTxt* pRecord = pAiTickParam->pRecord;
    const unsigned char nDifficulty = pAiTickParam->nDifficulty;
    D2SeedStrc* pSeed = UNITS_GetSeed(pUnit);
    if (pRecord->nSkill1 >= 0 && static_cast<int>(SEED_RollRandomNumber(pSeed) % 100) < pRecord->nChance[nDifficulty])
    {
        AITACTICS_UseSkillInRange(pGame, pUnit, pRecord->nSkill1Mode, pRecord->nSkill1, pUnit, pRecord->nRange[nDifficulty]);
        return;
    }
    sub_000000014042C5B0(pGame, pUnit, pRecord->nDelay[nDifficulty]);
}
