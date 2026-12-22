struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
extern D2SeedStrc g_0000000141D705A8;   // 0x0000000141D705A8
extern int g_000000014198C30C;   // 0x000000014198C30C
extern int g_000000014198C308;   // 0x000000014198C308

extern int g_0000000141EDA040[];   // 0x0000000141EDA040
extern int g_0000000141EDA960[];   // 0x0000000141EDA960
extern int g_0000000141EDA560[];   // 0x0000000141EDA560
extern unsigned char g_0000000141EDA450[];   // 0x0000000141EDA450
extern const unsigned char g_0000000141EDA550[8];   // 0x0000000141EDA550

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
// 0x00000001401510B0
void sub_00000001401510B0(int nIndex, int bEntering)
{
    D2SeedStrc tSeed = g_0000000141D705A8;
    int nX;
    if (bEntering)
        nX = g_000000014198C30C - 1 + (SEED_RollRandomNumber(&tSeed) & 7);
    else
        nX = SEED_RollLimitedRandomNumber(&tSeed, g_000000014198C30C);
    g_0000000141EDA040[nIndex] = nX;
    g_0000000141EDA960[nIndex] = SEED_RollLimitedRandomNumber(&tSeed, g_000000014198C308);
    g_0000000141EDA560[nIndex] = -1 - (int)(SEED_RollRandomNumber(&tSeed) % 10);
    unsigned int nColor = SEED_RollRandomNumber(&tSeed);
    g_0000000141D705A8 = tSeed;
    g_0000000141EDA450[nIndex] = g_0000000141EDA550[nColor & 7];
}
