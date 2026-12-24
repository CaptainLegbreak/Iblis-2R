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
struct Weather_1400B1ED0
{
    char p000[0x114];
    int nUsed;                              // 0x114
};

extern int g_PlayerIndex;   // 0x0000000141DD2314
static int g_0000000141DE119C;   // 0x0000000141DE119C
static int g_0000000141DE2FF0;   // 0x0000000141DE2FF0
static int g_0000000141DE3018;   // 0x0000000141DE3018
static int g_0000000141DE30A4;   // 0x0000000141DE30A4
static int g_00000001418E5E80;   // 0x00000001418E5E80
extern unsigned int g_0000000141C813A8;   // 0x0000000141C813A8
extern int g_000000014189D3E4;   // 0x000000014189D3E4
extern int g_000000014189D274;   // 0x000000014189D274
extern int g_000000014189D3E0;   // 0x000000014189D3E0
extern int g_0000000141DD23B8;   // 0x0000000141DD23B8
extern unsigned int g_0000000141D27634;   // 0x0000000141D27634
extern unsigned char g_0000000141D27636;   // 0x0000000141D27636
extern Weather_1400B1ED0* g_0000000141DE3058;   // 0x0000000141DE3058

// non-original: noalias, as the link knew it keeps neither pointer
__declspec(noalias) void sub_00000001400B1610(int* pRain, int* pMud);   // 0x00000001400B1610
D2UnitStrc* sub_000000014006B290(int nId);   // 0x000000014006B290
void* sub_00000001400F0180(int nSound, int nUnit, int nDelay, int nUnused, unsigned char bLoop);   // 0x00000001400F0180
void sub_00000001400EEF00(void* hSound, int nX, int nY);   // 0x00000001400EEF00
void sub_00000001404B8B60(int nLeft, int nTop, int nRight, int nBottom, unsigned char nRed, unsigned char nGreen, unsigned char nBlue, int nMode, int nUnused);   // 0x00000001404B8B60
void sub_00000001400B1370();   // 0x00000001400B1370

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
    const int nBottom = g_000000014189D3E4 - g_000000014189D274;
    int nLeft = 0;
    int nRight = g_000000014189D3E0;
    switch (g_0000000141DD23B8)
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
    sub_00000001404B8B60(nLeft, 0, nRight, nBottom, (unsigned char)g_0000000141D27634, (unsigned char)(g_0000000141D27634 >> 8), g_0000000141D27636, 5, 0);
}

// 0x00000001400B1ED0
void GFX_StepWeather()
{
    int bRain;
    int nMud;
    sub_00000001400B1610(&bRain, &nMud);

    D2UnitStrc* pPlayer = sub_000000014006B290(g_PlayerIndex);
    D2_ASSERT(pPlayer);

    D2SeedStrc* pSeed = &pPlayer->tSeed;

    if (g_0000000141DE119C && g_0000000141DE2FF0)
    {
        g_0000000141DE2FF0 -= 1;
        if (!g_0000000141DE2FF0)
        {
            if (!g_0000000141DE3018)
            {
                g_0000000141DE30A4 = 3;
                g_0000000141DE3018 = 1;
            }
            else
            {
                g_0000000141DE30A4 = SEED_RollInRange(pSeed, 500, 1500);
                g_0000000141DE3018 = 0;
                if (g_00000001418E5E80)
                {
                    const int nDelay = SEED_RollInRange(pSeed, 25, 50);
                    void* hSound = sub_00000001400F0180(0xCA, 0, nDelay, 0, 0);
                    if (hSound)
                        sub_00000001400EEF00(hSound, SEED_RollInRange(pSeed, -200, 400), SEED_RollInRange(pSeed, -200, 400));
                }
                else
                {
                    g_00000001418E5E80 = 1;
                }
            }
        }

        if (g_0000000141C813A8 >= 10)
        {
            GFX_DrawPanelShade();
            return;
        }
    }

    if (bRain && g_0000000141DE3058->nUsed)
        sub_00000001400B1370();
}
