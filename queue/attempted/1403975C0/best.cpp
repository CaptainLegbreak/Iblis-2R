#include "D2Assert.h"

struct Seed_1403975C0
{
    unsigned int nLow;                  // 0x00
    unsigned int nHigh;                 // 0x04
};

struct Unit
{
    char pad00[0x28];
    Seed_1403975C0 tSeed;               // 0x28
};
// iblis: differs only the seed at 0x28 is used here

int sub_000000014020E750(Unit* unit, int stat, unsigned short layer);   // 0x000000014020E750

static __forceinline unsigned int Random_1403975C0(Seed_1403975C0* pSeed)
{
    unsigned long long nNext = (unsigned long long)pSeed->nHigh + (unsigned long long)pSeed->nLow * 0x6AC690C5u;
    pSeed->nLow = (unsigned int)nNext;
    pSeed->nHigh = (unsigned int)(nNext >> 32);
    return (unsigned int)nNext;
}

static __forceinline int RollLimited_1403975C0(Seed_1403975C0* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    unsigned int nRandom = Random_1403975C0(pSeed);
    if (((unsigned int)nMax - 1) & (unsigned int)nMax)
        return nRandom % (unsigned int)nMax;
    return nRandom & ((unsigned int)nMax - 1);
}

// nValue * nPercent / 100, avoiding overflow for large operands.
static __forceinline int ApplyPercent_1403975C0(int nValue, int nPercent)
{
    if ((unsigned int)nValue > 0x100000)
    {
        if ((unsigned int)nValue >> 4 < 100)
            return (int)((long long)(unsigned int)nValue * nPercent / 100);
        return (unsigned int)nValue / 100 * nPercent;
    }
    if (nPercent > 0x10000)
    {
        if (nPercent >> 4 < 100)
            return (int)((long long)nValue * nPercent / 100);
        return nPercent / 100 * nValue;
    }
    return nPercent * nValue / 100;
}

// Rolls a value between the unit's two stats, each raised by the percent bonus stat when one is given.
// 0x00000001403975C0
int sub_00000001403975C0(Unit* pUnit, int nMinStat, int nMaxStat, int nPercentStat)
{
    int nMax = sub_000000014020E750(pUnit, nMaxStat, 0);
    if (nMax <= 0)
        return 0;
    int nMin = sub_000000014020E750(pUnit, nMinStat, 0);
    if (nMin <= 0)
        return 0;
    if (nMin > nMax)
    {
        int nTemp = nMin;
        nMin = nMax;
        nMax = nTemp;
    }
    if (nPercentStat != -1)
    {
        nPercentStat = sub_000000014020E750(pUnit, nPercentStat, 0);
        if (nPercentStat)
        {
            nMin += ApplyPercent_1403975C0(nMin, nPercentStat);
            nMax += ApplyPercent_1403975C0(nMax, nPercentStat);
        }
    }
    D2_ASSERT(pUnit);
    return nMin + RollLimited_1403975C0(&pUnit->tSeed, nMax - nMin);
}
