// Monster AI: rolls against the chance of the current state; either starts mode 4 on the target, moves toward the target, or waits.
#include "D2Assert.h"

struct D2GameStrc;
struct Seed_140496850
{
    unsigned int nLow;
    unsigned int nHigh;
};
struct D2UnitStrc
{
    char unk0x00[0x28];
    Seed_140496850 tSeed;                   // 0x28
};
struct ModeChange
{
    int nMode;                              // 0x00
    int n04;                                // 0x04
    D2UnitStrc* pUnit;                      // 0x08
    D2UnitStrc* pTarget;                    // 0x10
    unsigned long long n18, n20, n28;
};
struct MonStats_140496850
{
    char unk0x00[0x90];
    short aMoveChance[3];                   // 0x90
    short aWait[3];                         // 0x96
    short aAttackChance[3];                 // 0x9C
};
struct AiTick_140496850
{
    char unk0x00[0x10];
    D2UnitStrc* pTarget;                    // 0x10
    char unk0x18[0x24 - 0x18];
    int bNear;                              // 0x24
    MonStats_140496850* pStats;             // 0x28
    char unk0x30[0x3C - 0x30];
    unsigned char nDifficulty;              // 0x3C
};
void sub_00000001403E5120(D2UnitStrc*, int, ModeChange*);   // 0x00000001403E5120
int sub_00000001403E4A40(D2GameStrc*, ModeChange*, int);   // 0x00000001403E4A40
void sub_000000014042C5B0(D2GameStrc*, D2UnitStrc*, int);   // 0x000000014042C5B0
int sub_000000014042D620(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nPathType, int nMove, int nDirection);   // 0x000000014042D620

inline unsigned int Roll_140496850(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    Seed_140496850* pSeed = &pUnit->tSeed;
    unsigned long long nNext = (unsigned long long)pSeed->nLow * 0x6AC690C5ull + pSeed->nHigh;
    pSeed->nLow = (unsigned int)nNext;
    pSeed->nHigh = (unsigned int)(nNext >> 32);
    return (unsigned int)nNext;
}

inline int Percent_1(D2UnitStrc* pUnit) { return (int)(Roll_140496850(pUnit) % 100); }
// 0x0000000140496850
void sub_0000000140496850(D2GameStrc* pGame, D2UnitStrc* pUnit, AiTick_140496850* pTick)
{
    D2UnitStrc* pTarget = pTick->pTarget;
    const unsigned int nRoll = Roll_140496850(pUnit);
    MonStats_140496850* pStats = pTick->pStats;
    const unsigned char nDifficulty = pTick->nDifficulty;
    const int bNear = pTick->bNear;
    if (bNear)
    {
        if ((int)(nRoll % 100) < pStats->aAttackChance[nDifficulty])
        {
            ModeChange tEvent;
            sub_00000001403E5120(pUnit, 4, &tEvent);
            tEvent.pTarget = pTarget;
            sub_00000001403E4A40(pGame, &tEvent, 1);
            return;
        }
    }
    else if ((int)(nRoll % 100) < pStats->aMoveChance[nDifficulty])
    {
        sub_000000014042D620(pGame, pUnit, pTarget, 2, 12, 0);
        return;
    }
    sub_000000014042C5B0(pGame, pUnit, pStats->aWait[nDifficulty]);
}
