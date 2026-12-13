// Rolls a number in [nMin, nMax] from a seed (nMin when the range is empty): the seed's step (low * 0x6AC690C5 +
// high), then a mask for a power-of-two range or an unsigned modulo otherwise.

struct Seed_0000000140116E40
{
    unsigned int nLowSeed;      // 0x00
    unsigned int nHighSeed;     // 0x04
};

inline unsigned int SEED_RollRandomNumber(Seed_0000000140116E40* pSeed)
{
    unsigned long long nSeed = pSeed->nLowSeed * 1791398085ULL + pSeed->nHighSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(nSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(nSeed >> 32);
    return static_cast<unsigned int>(nSeed);
}

inline int SEED_RollLimitedRandomNumber(Seed_0000000140116E40* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return SEED_RollRandomNumber(pSeed) % static_cast<unsigned int>(nMax);
    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}

// 0x0000000140116E40
int sub_0000000140116E40(Seed_0000000140116E40* pSeed, int nMin, int nMax)
{
    if (nMin >= nMax)
        return nMin;
    return nMin + SEED_RollLimitedRandomNumber(pSeed, nMax - nMin + 1);
}
