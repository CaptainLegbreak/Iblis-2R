#include "D2Assert.h"

// GFX_StepWeather (1.14d 0x00473910, body from Iblis-Codex), D2R form: steps the lightning flash and its thunder
// (a sound placed at a random offset), shades the screen while a flash is on at 10 frames or more, and otherwise
// draws the rain where the level has it.

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2UnitStrc
{
    char p00[0x28];
    D2SeedStrc tSeed;                       // 0x28
};
struct Weather_1400C9490
{
    char p000[0x114];
    int nUsed;                              // 0x114
};

extern int g_PlayerIndex;   // 0x0000000141EBE5EC
static int g_0000000141ED2274;   // 0x0000000141ED2274
static int g_0000000141ED22C8;   // 0x0000000141ED22C8
static int g_0000000141ED22F0;   // 0x0000000141ED22F0
static int g_0000000141ED237C;   // 0x0000000141ED237C
static int g_00000001419D4E64;   // 0x00000001419D4E64
extern unsigned int g_0000000141D705B4;   // 0x0000000141D705B4
extern int g_000000014198C3C4;   // 0x000000014198C3C4
extern int g_000000014198C304;   // 0x000000014198C304
extern int g_000000014198C3C0;   // 0x000000014198C3C0
extern int g_0000000141EC1690;   // 0x0000000141EC1690
extern unsigned int g_0000000141E168B4;   // 0x0000000141E168B4
extern unsigned char g_0000000141E168B6;   // 0x0000000141E168B6
extern Weather_1400C9490* g_0000000141ED2330;   // 0x0000000141ED2330

// non-original: noalias, as the link knew it keeps neither pointer
__declspec(noalias) void sub_00000001400C8BD0(int* pRain, int* pMud);   // 0x00000001400C8BD0
D2UnitStrc* sub_0000000140073B10(int nId);   // 0x0000000140073B10
void* sub_000000014010F530(int nSound, int nUnit, int nDelay, int nUnused, unsigned char bLoop);   // 0x000000014010F530
void sub_000000014010E2C0(void* hSound, int nX, int nY);   // 0x000000014010E2C0
void sub_0000000140527430(int nLeft, int nTop, int nRight, int nBottom, unsigned char nRed, unsigned char nGreen, unsigned char nBlue, int nMode, int nUnused);   // 0x0000000140527430
void sub_00000001400C8930();   // 0x00000001400C8930

inline unsigned long long SEED_Roll(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    return lSeed;
}

inline int SEED_RollInRange(D2SeedStrc* pSeed, int nMin, unsigned int nRange)
{
    return nMin + (int)((unsigned int)SEED_Roll(pSeed) % nRange);
}

inline void GFX_DrawPanelShade()
{
    const int nBottom = g_000000014198C3C4 - g_000000014198C304;
    int nLeft = 0;
    int nRight = g_000000014198C3C0;
    switch (g_0000000141EC1690)
    {
    case 1:
        nRight -= nRight / 4 * 2;
        break;
    case 2:
        nLeft = nRight / 4 * 2;
        break;
    }
    if (nRight < nLeft || nBottom < 0)
        return;
    sub_0000000140527430(nLeft, 0, nRight, nBottom, (unsigned char)g_0000000141E168B4, (unsigned char)(g_0000000141E168B4 >> 8), g_0000000141E168B6, 5, 0);
}

// 0x00000001400C9490
void GFX_StepWeather()
{
    int bRain;
    int nMud;
    sub_00000001400C8BD0(&bRain, &nMud);

    D2UnitStrc* pPlayer = sub_0000000140073B10(g_PlayerIndex);
    D2_ASSERT(pPlayer);

    D2SeedStrc* pSeed = &pPlayer->tSeed;

    if (g_0000000141ED2274 && g_0000000141ED22C8)
    {
        g_0000000141ED22C8 -= 1;
        if (!g_0000000141ED22C8)
        {
            if (!g_0000000141ED22F0)
            {
                g_0000000141ED237C = 3;
                g_0000000141ED22F0 = 1;
            }
            else
            {
                g_0000000141ED237C = SEED_RollInRange(pSeed, 500, 1500);
                g_0000000141ED22F0 = 0;
                if (g_00000001419D4E64)
                {
                    const int nDelay = SEED_RollInRange(pSeed, 25, 50);
                    void* hSound = sub_000000014010F530(0xCA, 0, nDelay, 0, 0);
                    if (hSound)
                        sub_000000014010E2C0(hSound, SEED_RollInRange(pSeed, -200, 400), SEED_RollInRange(pSeed, -200, 400));
                }
                else
                {
                    g_00000001419D4E64 = 1;
                }
            }
        }

        if (g_0000000141D705B4 >= 10)
        {
            GFX_DrawPanelShade();
            return;
        }
    }

    if (bRain && g_0000000141ED2330->nUsed)
        sub_00000001400C8930();
}
