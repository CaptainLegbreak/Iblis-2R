// Monster AI setup: clears the first AI parameter, sets the second from the monster's per-difficulty AI parameter + 1,
// and the third to a coin flip from the unit's seed.
#include "D2Assert.h"

struct D2GameStrc;

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};

struct D2UnitStrc
{
    char unk0x00[0x28];
    D2SeedStrc pSeed;                       // 0x28
};

struct D2AiControlStrc
{
    char unk0x00[0x44];
    int dwAiParam[3];                       // 0x44
};

struct D2MonStatsTxt
{
    char unk0x00[0x9C];
    short wAiParam[1];                      // 0x9C, indexed by difficulty
};

struct D2AiTickParamStrc
{
    D2AiControlStrc* pAiControl;            // 0x00
    char unk0x08[0x28 - 0x08];
    D2MonStatsTxt* pMonstatsTxt;            // 0x28
    char unk0x30[0x3C - 0x30];
    unsigned char nDifficulty;              // 0x3C
};

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long nSeed = pSeed->nLowSeed * 1791398085ULL + pSeed->nHighSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(nSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(nSeed >> 32);
    return static_cast<unsigned int>(nSeed);
}

inline unsigned int ITEMS_RollRandomNumber(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return SEED_RollRandomNumber(&pUnit->pSeed);
}

// 0x000000014048D9A0
void sub_000000014048D9A0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    D2AiControlStrc* pAiControl = pAiTickParam->pAiControl;
    D2MonStatsTxt* pMonStatsTxt = pAiTickParam->pMonstatsTxt;
    unsigned char nDifficulty = pAiTickParam->nDifficulty;
    pAiControl->dwAiParam[0] = -1;
    pAiControl->dwAiParam[1] = pMonStatsTxt->wAiParam[nDifficulty] + 1;
    pAiControl->dwAiParam[2] = ITEMS_RollRandomNumber(pUnit) & 1;
}
