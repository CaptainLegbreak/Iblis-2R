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

struct D2UnitStrc;
struct D2GameStrc;
struct D2AiControlStrc
{
    char unk0x00[0x44];
    int nNextFrame;                         // 0x44
    char unk0x48[0x18];
    D2GameStrc* pGame;                      // 0x60
    int nOwnerGUID;                         // 0x68
    int nOwnerType;                         // 0x6C
};
struct D2MonsterDataStrc
{
    char unk0x00[0x38];
    D2AiControlStrc* pAiControl;            // 0x38
    char unk0x40[0x30];
    int nState;                             // 0x70
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    int mode;                               // 0x00C
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char unk0x18[0x10];
    D2SeedStrc tSeed;                       // 0x028
    char unk0x30[0x8];
    union
    {
        D2DynamicPathStrc* pDynamicPath;
        D2UnitStaticPathStrc* pStaticPath;
    };                                      // 0x038
};

struct D2GameStrc
{
    char unk0x00[0x170];
    int frame;                              // 0x170
};

struct D2MonStatsTxt
{
    char unk0x00[0x90];
    short nRange[3];                        // 0x90
    short nDelay[3];                        // 0x96
};
struct D2AiTickParamStrc
{
    D2AiControlStrc* pAiControl;            // 0x00
    char unk0x08[0x20];
    const D2MonStatsTxt* pRecord;           // 0x28
    char unk0x30[0xC];
    unsigned char nDifficulty;              // 0x3C
};
D2UnitStrc* sub_00000001403772D0(D2GameStrc* pGame, int nUnitType, int nUnitGUID);   // 0x00000001403772D0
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

inline unsigned long long SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    const unsigned long long nSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(nSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(nSeed >> 32);
    return nSeed;
}

inline unsigned int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return static_cast<unsigned int>(SEED_RollRandomNumber(pSeed)) % static_cast<unsigned int>(nMax);
    return static_cast<unsigned int>(SEED_RollRandomNumber(pSeed)) & (nMax - 1);
}

__forceinline void AITACTICS_UseSkillInRange(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nMode, int nSkill, D2UnitStrc* pCenter, int nRange)
{
    D2SeedStrc* pSeed = UNITS_GetSeed(pUnit);
    const int nX = UNITS_GetXPosition(pCenter) + SEED_RollLimitedRandomNumber(pSeed, 2 * nRange) - nRange;
    const int nY = UNITS_GetYPosition(pCenter) + SEED_RollLimitedRandomNumber(pSeed, 2 * nRange) - nRange;
    UseSkill(pGame, pUnit, nMode, nSkill, nullptr, nX, nY, 0);
}

inline int UNITS_GetUnitMode(D2UnitStrc* pUnit)
{
    return pUnit ? pUnit->mode : 0;
}

inline bool MONSTERS_IsInState3Or19(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1 || !pUnit->pMonsterData)
        return false;
    switch (pUnit->pMonsterData->nState)
    {
    case 3:
    case 19:
        return true;
    default:
        return false;
    }
}

inline D2AiControlStrc* AIGENERAL_GetAiControlFromUnit(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 1 && pUnit->pMonsterData)
        return pUnit->pMonsterData->pAiControl;
    return nullptr;
}

inline D2UnitStrc* AIGENERAL_GetAiOwner(D2UnitStrc* pUnit)
{
    D2AiControlStrc* pAiControl = AIGENERAL_GetAiControlFromUnit(pUnit);
    if (!pAiControl || !pAiControl->pGame)
        return nullptr;
    return sub_00000001403772D0(pAiControl->pGame, pAiControl->nOwnerType, pAiControl->nOwnerGUID);
}

// AI of a pet that casts at a random place around its owner: closer while the owner runs, and again once its delay is over.
// 0x0000000140489520
void sub_0000000140489520(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    const D2MonStatsTxt* pRecord = pAiTickParam->pRecord;
    const unsigned char nDifficulty = pAiTickParam->nDifficulty;
    D2AiControlStrc* pAiControl = pAiTickParam->pAiControl;
    D2UnitStrc* pOwner = AIGENERAL_GetAiOwner(pUnit);
    const int nOwnerMode = UNITS_GetUnitMode(pOwner);
    int nRange = pRecord->nRange[nDifficulty];
    if (nOwnerMode == 3)
        nRange /= 2;
    if (pAiControl->nNextFrame >= pGame->frame && nOwnerMode != 3 && !MONSTERS_IsInState3Or19(pUnit))
    {
        sub_000000014042C5B0(pGame, pUnit, pRecord->nDelay[nDifficulty]);
        return;
    }
    AITACTICS_UseSkillInRange(pGame, pUnit, 9, 292, pOwner, nRange);
    pAiControl->nNextFrame = pRecord->nDelay[nDifficulty] + pGame->frame;
}
