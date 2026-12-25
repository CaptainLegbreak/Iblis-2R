#include "D2Assert.h"
struct Seed_1404420E0
{
    unsigned int nLow;
    unsigned int nHigh;
};
struct D2UnitStrc
{
    char pad000[0x28];
    Seed_1404420E0 tSeed;                        // 0x28
};
inline unsigned int Roll_1404420E0(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    unsigned long long nNext = pUnit->tSeed.nLow * 0x6AC690C5ull + pUnit->tSeed.nHigh;
    pUnit->tSeed.nLow = static_cast<unsigned int>(nNext);
    pUnit->tSeed.nHigh = static_cast<unsigned int>(nNext >> 32);
    return static_cast<unsigned int>(nNext);
}
struct AiControl_1404420E0
{
    char pad000[0x44];
    int nTargetId;                          // 0x44
    int nCount;                             // 0x48
    int nSide;                              // 0x4C
};
struct MonStats_1404420E0
{
    char pad000[0x9C];
    short aCount[3];                        // 0x9C
};
struct AiTick_1404420E0
{
    AiControl_1404420E0* pAiControl;             // 0x00
    char pad008[0x28 - 0x08];
    MonStats_1404420E0* pMonStats;               // 0x28
    char pad030[0x38 - 0x30];
    unsigned char nDifficulty;              // 0x38
};

// Starts the monster's AI: no target, the difficulty's count and a side by chance.
// 0x00000001404420E0
void sub_00000001404420E0(void* pGame, D2UnitStrc* pUnit, AiTick_1404420E0* pTick)
{
    AiControl_1404420E0* pAiControl = pTick->pAiControl;
    MonStats_1404420E0* pMonStats = pTick->pMonStats;
    const int nDifficulty = pTick->nDifficulty;
    pAiControl->nTargetId = -1;
    pAiControl->nCount = pMonStats->aCount[nDifficulty] + 1;
    pAiControl->nSide = Roll_1404420E0(pUnit) & 1;
}
