#include "D2Assert.h"

struct D2GameStrc;
struct Seed_1404A2210
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2UnitStrc
{
    char pad00[0x28];
    Seed_1404A2210 seed;                    // 0x28
};

__forceinline unsigned int SEED_RollRandomNumber(Seed_1404A2210* pSeed)
{
    unsigned long long n = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nHighSeed = (unsigned int)(n >> 32);
    pSeed->nLowSeed = (unsigned int)n;
    return (unsigned int)n;
}

__forceinline int SEED_RollLimitedRandomNumber(Seed_1404A2210* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    unsigned int nCount = nMax;
    if (nCount & (nCount - 1))
        return SEED_RollRandomNumber(pSeed) % nCount;
    return SEED_RollRandomNumber(pSeed) & (nCount - 1);
}

struct Params_1404A2210
{
    char pad00[0x96];
    short aFirstChance[3];                  // 0x96
    short aSecondChance[3];                 // 0x9C
};

struct SearchData_1404A2210
{
    void* p00;                              // 0x00
    D2UnitStrc* pSecond;                    // 0x08
    D2UnitStrc* pFirst;                     // 0x10
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    char pad20[0x14];
    int n34;                                // 0x34
    int n38;                                // 0x38
    char pad3C[0x04];
    int n40;                                // 0x40
    char pad44[0x24];
};

// What the search fills in: the two candidates it found.
struct Search_1404A2210 : SearchData_1404A2210
{
    __forceinline Search_1404A2210() : SearchData_1404A2210()
    {
        n18 = 0x7FFFFFFF;
        n1C = 0x7FFFFFFF;
        n34 = 0;
        n38 = 0x7FFFFFFF;
        n40 = 0;
    }
};

D2UnitStrc* sub_0000000140414A50(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pContext, void* pfnCallback, int nFlag);   // 0x0000000140414A50
// iblis: differs here its result, the unit the search found, is used
void sub_00000001404A2060();   // 0x00000001404A2060

// Searches around the unit and picks the first candidate or the second by the difficulty's chances, else the default.
// 0x00000001404A2210
D2UnitStrc* sub_00000001404A2210(D2GameStrc* pGame, D2UnitStrc* pUnit, Params_1404A2210* pParams, D2UnitStrc* pDefault, unsigned char nDifficulty)
{
    D2_ASSERT(pUnit);
    Search_1404A2210 tSearch;
    sub_0000000140414A50(pGame, pUnit, &tSearch, sub_00000001404A2060, 1);
    D2UnitStrc* pResult = pDefault;
    if (tSearch.pFirst && SEED_RollLimitedRandomNumber(&pUnit->seed, 100) < pParams->aFirstChance[nDifficulty])
        pResult = tSearch.pFirst;
    else if (tSearch.pSecond && SEED_RollLimitedRandomNumber(&pUnit->seed, 100) < pParams->aSecondChance[nDifficulty])
        pResult = tSearch.pSecond;
    return pResult;
}
