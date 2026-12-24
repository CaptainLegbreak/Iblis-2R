// Ambient update step: catches the effect's frame up with the clock, eases the current level toward the target by
// one or two a step, and when its timer runs out rolls a new timer and target from the seed (wide or narrow by the
// mode); then counts down a second timer that fires an event.
#include "D2Assert.h"

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct Effect_1400B19A0
{
    char p000[0x114];
    int nFrame;                             // 0x114
};
struct Registry_140244490;

extern Effect_1400B19A0* g_0000000141DE3058;   // 0x0000000141DE3058
extern unsigned int g_0000000141DE306C;   // 0x0000000141DE306C
extern int g_0000000141DE3020;   // 0x0000000141DE3020
extern int g_0000000141DE30A0;   // 0x0000000141DE30A0
extern int g_0000000141DE3038;   // 0x0000000141DE3038
extern int g_0000000141DE303C;   // 0x0000000141DE303C
extern long long g_0000000141DE3050;   // 0x0000000141DE3050
extern int g_0000000141DE2FE8;   // 0x0000000141DE2FE8
extern int g_0000000141DE119C;   // 0x0000000141DE119C
extern int g_0000000141DE30A4;   // 0x0000000141DE30A4
extern int g_0000000141DE2FF0;   // 0x0000000141DE2FF0

void sub_00000001400B0DF0(D2SeedStrc* pSeed);   // 0x00000001400B0DF0
Registry_140244490* sub_0000000140244490();   // 0x0000000140244490
void sub_000000014006E4A0(char* pTarget, const void* pEvent);   // 0x000000014006E4A0

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    return static_cast<unsigned int>(lSeed);
}

inline unsigned int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return SEED_RollRandomNumber(pSeed) % static_cast<unsigned int>(nMax);
    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}

// 0x00000001400B19A0
void sub_00000001400B19A0(D2SeedStrc* pSeed)
{
    while (g_0000000141DE3058->nFrame < static_cast<int>(g_0000000141DE306C))
        sub_00000001400B0DF0(pSeed);

    const int nStep = g_0000000141DE3020 ? 1 : 2;
    const int nTarget = g_0000000141DE30A0;
    const int nCurrent = g_0000000141DE3038;
    if (nTarget < nCurrent)
    {
        const int nNext = nCurrent - nStep;
        g_0000000141DE3038 = nTarget > nNext ? nTarget : nNext;
    }
    else if (nTarget > nCurrent)
    {
        const int nNext = nCurrent + nStep;
        g_0000000141DE3038 = nTarget < nNext ? nTarget : nNext;
    }

    if (g_0000000141DE303C-- == 1)
    {
        if (g_0000000141DE3020)
        {
            g_0000000141DE303C = SEED_RollRandomNumber(pSeed) % 875 + 250;
            g_0000000141DE30A0 = g_0000000141DE2FE8 + SEED_RollLimitedRandomNumber(pSeed, static_cast<int>(g_0000000141DE3050));
        }
        else
        {
            g_0000000141DE303C = SEED_RollRandomNumber(pSeed) % 375 + 125;
            g_0000000141DE30A0 = SEED_RollRandomNumber(pSeed) % 71 + 92;
        }
    }

    if (g_0000000141DE119C && g_0000000141DE30A4-- == 1)
    {
        g_0000000141DE2FF0 = 1;
        Registry_140244490* pRegistry = sub_0000000140244490();
        int nEvent = g_0000000141DE2FF0;
        sub_000000014006E4A0(reinterpret_cast<char*>(pRegistry) + 0x3E8, &nEvent);
    }
}
