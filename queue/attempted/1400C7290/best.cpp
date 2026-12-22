#include "D2Assert.h"

struct D2SeedStrc { unsigned int nLowSeed; unsigned int nHighSeed; };
struct Unit { char p0[0x28]; D2SeedStrc seed; };

extern int g_0000000141D6C360;   // 0x0000000141D6C360
extern int g_0000000141ED229C;   // 0x0000000141ED229C
extern int g_PlayerIndex;        // 0x0000000141EBE5EC
extern int g_0000000141ED22CC;   // 0x0000000141ED22CC
extern int g_0000000141ED2274;   // 0x0000000141ED2274
extern int g_0000000141ED230C;   // 0x0000000141ED230C
extern int g_0000000141ED2344;   // 0x0000000141ED2344

Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
void sub_00000001400C7520(int);        // 0x00000001400C7520
void sub_00000001400C7060();           // 0x00000001400C7060

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long n = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = (unsigned int)n;
    pSeed->nHighSeed = (unsigned int)(n >> 32);
    return (unsigned int)n;
}

// Switches to mode 0..3 (blocked while either lock flag is set, except for the mode that flag allows), then runs the mode's setup.
// 0x00000001400C7290
void sub_00000001400C7290(int nMode)
{
    D2_ASSERT(nMode >= 0 && nMode <= 3);
    if (g_0000000141D6C360 && nMode != 0)
        return;
    if (g_0000000141ED229C && nMode != 2)
        return;
    g_0000000141ED22CC = nMode;
    Unit* pPlayer = sub_0000000140073B10(g_PlayerIndex);
    D2_ASSERT(pPlayer);
    switch (nMode)
    {
    case 0:
        g_0000000141ED2344 = 0;
        break;
    case 1:
        sub_00000001400C7520(0);
        g_0000000141ED230C = SEED_RollRandomNumber(&pPlayer->seed) % 224 + 32;
        break;
    case 2:
        sub_00000001400C7060();
        break;
    case 3:
        g_0000000141ED2274 = 0;
        break;
    }
}
