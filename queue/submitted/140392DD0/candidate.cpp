// Rolls a value between a minimum and maximum after scaling each by its own percentage bonus, plus a flat bonus,
// never below 0. The scaling is DATATBLS_ApplyRatio(value, percent, 100), with its overflow guards.
#include "D2Assert.h"

struct D2SeedStrc
{
    unsigned int nLowSeed;  // 0x00
    unsigned int nHighSeed; // 0x04
};

struct SeedOwner_0000000140392DD0
{
    char pad00[0x28];
    D2SeedStrc tSeed; // 0x28
};

static inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long nSeed = pSeed->nLowSeed * 1791398085ULL + pSeed->nHighSeed;
    pSeed->nHighSeed = static_cast<unsigned int>(nSeed >> 32);
    pSeed->nLowSeed = static_cast<unsigned int>(nSeed);
    return static_cast<unsigned int>(nSeed);
}

static inline int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return SEED_RollRandomNumber(pSeed) % static_cast<unsigned int>(nMax);
    { auto r_ = SEED_RollRandomNumber(pSeed) & (nMax - 1); return r_; }
}

static inline int DATATBLS_ApplyRatio(int nValue, int nMultiplier, int nDivisor)
{
    if (!nDivisor)
        return 0;
    if (nValue > 0x100000)
    {
        if (nDivisor > (nValue >> 4))
            return (int)((long long)nValue * nMultiplier / nDivisor);
        return nMultiplier * (nValue / nDivisor);
    }
    if (nMultiplier > 0x10000)
    {
        if (nDivisor > (nMultiplier >> 4))
            return (int)((long long)nValue * nMultiplier / nDivisor);
        return nValue * (nMultiplier / nDivisor);
    }
    return nValue * nMultiplier / nDivisor;
}

// 0x0000000140392DD0
int sub_0000000140392DD0(SeedOwner_0000000140392DD0* pOwner, int nMin, int nMax, int nMinPercent, int nMaxPercent,
                         int nBonus)
{
    int nResult = nBonus;
    if (nMax > 0)
    {
        nMin += DATATBLS_ApplyRatio(nMin, nMinPercent, 100);
        nMax += DATATBLS_ApplyRatio(nMax, nMaxPercent, 100);
        if (nMax > nMin)
        {
            D2_ASSERT(pOwner);
            nResult += SEED_RollLimitedRandomNumber(&pOwner->tSeed, nMax - nMin) + nMin;
        }
        else
            nResult += nMin;
    }
    return nResult < 0 ? 0 : nResult;
}
