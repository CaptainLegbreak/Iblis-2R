struct D2SeedStrc
{
    unsigned int nLowSeed;  // 0x00
    unsigned int nHighSeed; // 0x04
};
extern D2SeedStrc g_0000000141C7E298; // 0x0000000141C7E298
extern int g_000000014189D27C;        // 0x000000014189D27C
extern int g_000000014189D278;        // 0x000000014189D278

extern int g_0000000141DEADA0[];                  // 0x0000000141DEADA0
extern int g_0000000141DEB6C0[];                  // 0x0000000141DEB6C0
extern int g_0000000141DEB2C0[];                  // 0x0000000141DEB2C0
extern unsigned char g_0000000141DEB1B0[];        // 0x0000000141DEB1B0
extern const unsigned char g_0000000141DEB2B0[8]; // 0x0000000141DEB2B0

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long nNew = pSeed->nLowSeed * 0x6AC690C5ull + pSeed->nHighSeed;
    pSeed->nHighSeed = *(unsigned int*)((char*)&nNew + 4);
    pSeed->nLowSeed = *(unsigned int*)&nNew;
    return pSeed->nLowSeed;
}

inline unsigned int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, const int& nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return (unsigned int)SEED_RollRandomNumber(pSeed) % (unsigned int)nMax;
    return (unsigned int)SEED_RollRandomNumber(pSeed) & (nMax - 1);
}

// Places one star at random: x on the screen (or just past its right edge when entering), y on the screen, a depth
// and a colour.
// 0x0000000140125F70
void sub_0000000140125F70(int nIndex, int bEntering)
{
    int nX;
    if (bEntering)
        nX = g_000000014189D27C - 1 + (SEED_RollRandomNumber(&g_0000000141C7E298) & 7);
    else
        nX = SEED_RollLimitedRandomNumber(&g_0000000141C7E298, g_000000014189D27C);
    g_0000000141DEADA0[nIndex] = nX;
    g_0000000141DEB6C0[nIndex] = SEED_RollLimitedRandomNumber(&g_0000000141C7E298, g_000000014189D278);
    g_0000000141DEB2C0[nIndex] = ~(int)(SEED_RollRandomNumber(&g_0000000141C7E298) % 5);
    unsigned char nColor = SEED_RollLimitedRandomNumber(&g_0000000141C7E298, 8);
    g_0000000141DEB1B0[nIndex] = g_0000000141DEB2B0[nColor & 7];
}
