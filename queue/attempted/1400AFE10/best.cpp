#include "D2Assert.h"

struct D2SeedStrc { unsigned int nLowSeed; unsigned int nHighSeed; };
struct Unit { char p0[0x28]; D2SeedStrc seed; };

extern int g_0000000141C7D154;   // 0x0000000141C7D154
extern int g_0000000141DE2FC4;   // 0x0000000141DE2FC4
extern int g_PlayerIndex;        // 0x0000000141DD2314
extern int g_0000000141DE2FF4;   // 0x0000000141DE2FF4
extern int g_0000000141DE119C;   // 0x0000000141DE119C
extern int g_0000000141DE3034;   // 0x0000000141DE3034
extern int g_0000000141DE306C;   // 0x0000000141DE306C

Unit* sub_000000014006B290(int nId);   // 0x000000014006B290
void sub_00000001400B00A0(int);        // 0x00000001400B00A0
void sub_00000001400AFBE0();           // 0x00000001400AFBE0

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long n = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = (unsigned int)n;
    pSeed->nHighSeed = (unsigned int)(n >> 32);
    return (unsigned int)n;
}

// Switches to mode 0..3 (blocked while either lock flag is set, except for the mode that flag allows), then runs the mode's setup.
// 0x00000001400AFE10
void sub_00000001400AFE10(int nMode)
{
    D2_ASSERT(nMode >= 0 && nMode <= 3);
    if (g_0000000141C7D154 && nMode != 0)
        return;
    if (g_0000000141DE2FC4 && nMode != 2)
        return;
    g_0000000141DE2FF4 = nMode;
    Unit* pPlayer = sub_000000014006B290(g_PlayerIndex);
    D2_ASSERT(pPlayer);
    switch (nMode)
    {
    case 0:
        g_0000000141DE306C = 0;
        break;
    case 1:
        sub_00000001400B00A0(0);
        g_0000000141DE3034 = SEED_RollRandomNumber(&pPlayer->seed) % 224 + 32;
        break;
    case 2:
        sub_00000001400AFBE0();
        break;
    case 3:
        g_0000000141DE119C = 0;
        break;
    }
}
