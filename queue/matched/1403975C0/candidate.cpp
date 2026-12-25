#include "D2Assert.h"

struct Seed_1403975C0
{
    unsigned int nLow;                  // 0x00
    unsigned int nHigh;                 // 0x04
};

struct Unit
{
    char pad00[0x28];
    Seed_1403975C0 pSeed;               // 0x28
};
// iblis: differs only the seed at 0x28 is used here

int sub_000000014020E750(Unit* unit, int stat, unsigned short layer);   // 0x000000014020E750

static __forceinline unsigned long long Random_1403975C0(Seed_1403975C0* pSeed)
{
    unsigned long long nNext = (unsigned long long)pSeed->nHigh + (unsigned long long)pSeed->nLow * 0x6AC690C5u;
    pSeed->nLow = (unsigned int)nNext;
    pSeed->nHigh = (unsigned int)(nNext >> 32);
    return nNext;

}

static __forceinline unsigned int RollLimited_1403975C0(Seed_1403975C0* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return static_cast<unsigned int>(Random_1403975C0(pSeed)) % nMax;
    return static_cast<unsigned int>(Random_1403975C0(pSeed)) & (nMax - 1);

}

// nValue * nMultiplier / nDivisor, avoiding overflow for large operands.
inline int DATATBLS_ApplyRatio(int nValue, int nMultiplier, int nDivisor)
{
    if (!nDivisor)
        return 0;
    if (nValue > 0x100000)
    {
        if (nDivisor > (nValue >> 4))
            return static_cast<int>(static_cast<long long>(nValue) * nMultiplier / nDivisor);
        return nValue / nDivisor * nMultiplier;
    }
    if (nMultiplier > 0x10000)
    {
        if (nDivisor > (nMultiplier >> 4))
            return static_cast<int>(static_cast<long long>(nValue) * nMultiplier / nDivisor);
        return nMultiplier / nDivisor * nValue;
    }
    return nValue * nMultiplier / nDivisor;
}

// Rolls a value between the unit's two stats, each raised by the percent bonus stat when one is given.
// 0x00000001403975C0
int MISSMODE_RollDamageValue(Unit* pUnit, int nMinStat, int nMaxStat, int nPercentStat)
{
    int nMin;
    int nMax = sub_000000014020E750(pUnit, nMaxStat, 0);
    if (nMax <= 0)
        return 0;
    nMin = sub_000000014020E750(pUnit, nMinStat, 0);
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
        if (const int nBonus = sub_000000014020E750(pUnit, nPercentStat, 0))
        {
            nMin += DATATBLS_ApplyRatio(nMin, nBonus, 100);
            nMax += DATATBLS_ApplyRatio(nMax, nBonus, 100);
        }
    }
    D2_ASSERT(pUnit);
    return nMin + RollLimited_1403975C0(&pUnit->pSeed, nMax - nMin);
}
