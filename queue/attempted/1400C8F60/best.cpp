// Ambient update step: catches the effect's frame up with the clock, eases the current level toward the target by
// one or two a step, and when its timer runs out rolls a new timer and target from the seed (wide or narrow by the
// mode); then counts down a second timer that fires an event.
#include "D2Assert.h"

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct Effect_1400C8F60
{
    char p000[0x114];
    int nFrame;                             // 0x114
};
struct Registry_14028B4C0;

extern Effect_1400C8F60* g_0000000141ED2330;   // 0x0000000141ED2330
extern unsigned int g_0000000141ED2344;   // 0x0000000141ED2344
extern int g_0000000141ED22F8;   // 0x0000000141ED22F8
extern int g_0000000141ED2378;   // 0x0000000141ED2378
extern int g_0000000141ED2310;   // 0x0000000141ED2310
extern int g_0000000141ED2314;   // 0x0000000141ED2314
extern long long g_0000000141ED2328;   // 0x0000000141ED2328
extern int g_0000000141ED22C0;   // 0x0000000141ED22C0
extern int g_0000000141ED2274;   // 0x0000000141ED2274
extern int g_0000000141ED237C;   // 0x0000000141ED237C
extern int g_0000000141ED22C8;   // 0x0000000141ED22C8

void sub_00000001400C8310(D2SeedStrc* pSeed);   // 0x00000001400C8310
Registry_14028B4C0* sub_000000014028B4C0();   // 0x000000014028B4C0
void sub_00000001400780C0(char* pTarget, const void* pEvent);   // 0x00000001400780C0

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

// 0x00000001400C8F60
void sub_00000001400C8F60(D2SeedStrc* pSeed)
{
    while (g_0000000141ED2330->nFrame < static_cast<int>(g_0000000141ED2344))
        sub_00000001400C8310(pSeed);

    const int nStep = g_0000000141ED22F8 ? 1 : 2;
    const int nTarget = g_0000000141ED2378;
    const int nCurrent = g_0000000141ED2310;
    if (nTarget < nCurrent)
    {
        const int nNext = nCurrent - nStep;
        g_0000000141ED2310 = nTarget > nNext ? nTarget : nNext;
    }
    else if (nTarget > nCurrent)
    {
        const int nNext = nCurrent + nStep;
        g_0000000141ED2310 = nTarget < nNext ? nTarget : nNext;
    }

    if (g_0000000141ED2314-- == 1)
    {
        if (g_0000000141ED22F8)
        {
            g_0000000141ED2314 = SEED_RollRandomNumber(pSeed) % 875 + 250;
            g_0000000141ED2378 = g_0000000141ED22C0 + SEED_RollLimitedRandomNumber(pSeed, static_cast<int>(g_0000000141ED2328));
        }
        else
        {
            g_0000000141ED2314 = SEED_RollRandomNumber(pSeed) % 375 + 125;
            g_0000000141ED2378 = SEED_RollRandomNumber(pSeed) % 71 + 92;
        }
    }

    if (g_0000000141ED2274 && g_0000000141ED237C-- == 1)
    {
        g_0000000141ED22C8 = 1;
        Registry_14028B4C0* pRegistry = sub_000000014028B4C0();
        int nEvent = g_0000000141ED22C8;
        sub_00000001400780C0(reinterpret_cast<char*>(pRegistry) + 0x3E8, &nEvent);
    }
}
