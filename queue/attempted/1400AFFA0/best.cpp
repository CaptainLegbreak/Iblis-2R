// Rolls three values from the player unit's seed into four globals (a 375-wide value from 125, a 1500-wide one from
// 500, and one of 71 from 92 stored twice); with no player unit, fixed defaults.
struct D2SeedStrc
{
    unsigned int nLowSeed;      // 0x00
    unsigned int nHighSeed;     // 0x04
};

struct D2UnitStrc
{
    char _unk0x00[0x28];
    D2SeedStrc pSeed;           // 0x28
};

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long nSeed = pSeed->nLowSeed * 1791398085ULL + pSeed->nHighSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(nSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(nSeed >> 32);
    return static_cast<unsigned int>(nSeed);
}

inline int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return SEED_RollRandomNumber(pSeed) % static_cast<unsigned int>(nMax);
    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}

D2UnitStrc* sub_000000014006B290(int);   // 0x000000014006B290
extern int g_PlayerIndex;   // 0x0000000141DD2314
extern int g_0000000141DE3038;   // 0x0000000141DE3038
extern int g_0000000141DE303C;   // 0x0000000141DE303C
extern int g_0000000141DE30A0;   // 0x0000000141DE30A0
extern int g_0000000141DE30A4;   // 0x0000000141DE30A4

// 0x00000001400AFFA0
void sub_00000001400AFFA0()
{
    D2UnitStrc* pPlayer = sub_000000014006B290(g_PlayerIndex);
    if (pPlayer)
    {
        int nA = SEED_RollLimitedRandomNumber(&pPlayer->pSeed, 375);
        int nB = SEED_RollLimitedRandomNumber(&pPlayer->pSeed, 1500);
        int nC = SEED_RollLimitedRandomNumber(&pPlayer->pSeed, 71);
        g_0000000141DE30A4 = nB + 500;
        g_0000000141DE3038 = nC + 92;
        g_0000000141DE30A0 = g_0000000141DE3038;
        g_0000000141DE303C = nA + 125;
    }
    else
    {
        g_0000000141DE3038 = 127;
        g_0000000141DE30A0 = 127;
        g_0000000141DE303C = 312;
        g_0000000141DE30A4 = 1250;
    }
}
