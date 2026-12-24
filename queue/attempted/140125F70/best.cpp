struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
extern D2SeedStrc g_0000000141C7E298;   // 0x0000000141C7E298
extern int g_000000014189D27C;   // 0x000000014189D27C
extern int g_000000014189D278;   // 0x000000014189D278

extern int g_0000000141DEADA0[];   // 0x0000000141DEADA0
extern int g_0000000141DEB6C0[];   // 0x0000000141DEB6C0
extern int g_0000000141DEB2C0[];   // 0x0000000141DEB2C0
extern unsigned char g_0000000141DEB1B0[];   // 0x0000000141DEB1B0
extern const unsigned char g_0000000141DEB2B0[8];   // 0x0000000141DEB2B0

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long nValue = (unsigned long long)pSeed->nLowSeed * 0x6AC690C5 + pSeed->nHighSeed;
    pSeed->nLowSeed = (unsigned int)nValue;
    pSeed->nHighSeed = (unsigned int)(nValue >> 32);
    return pSeed->nLowSeed;
}

inline int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax > 0)
    {
        if ((nMax - 1) & nMax)
            return SEED_RollRandomNumber(pSeed) % nMax;
        return SEED_RollRandomNumber(pSeed) & (nMax - 1);
    }
    return 0;
}

// Places one star at random: x on the screen (or just past its right edge when entering), y on the screen, a depth
// and a colour.
// 0x0000000140125F70
void sub_0000000140125F70(int nIndex, int bEntering)
{
    D2SeedStrc tSeed = g_0000000141C7E298;
    int nX;
    if (bEntering)
        nX = g_000000014189D27C - 1 + (SEED_RollRandomNumber(&tSeed) & 7);
    else
        nX = SEED_RollLimitedRandomNumber(&tSeed, g_000000014189D27C);
    g_0000000141DEADA0[nIndex] = nX;
    g_0000000141DEB6C0[nIndex] = SEED_RollLimitedRandomNumber(&tSeed, g_000000014189D278);
    g_0000000141DEB2C0[nIndex] = -1 - (int)(SEED_RollRandomNumber(&tSeed) % 10);
    unsigned int nColor = SEED_RollRandomNumber(&tSeed);
    g_0000000141C7E298 = tSeed;
    g_0000000141DEB1B0[nIndex] = g_0000000141DEB2B0[nColor & 7];
}
