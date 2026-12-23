// Iblis-Codex: ApplyUnitLight (Source/D2Client/GAME/Wall2.cpp). The game has one light grid, so link-time code generation
// put its address in place of `this`.
#include "D2Assert.h"

struct D2SeedStrc
{
    unsigned int nLow;                      // 0x00
    unsigned int nHigh;                     // 0x04
};
struct D2GridRectStrc
{
    int nLeft;                              // 0x00
    int nTop;                               // 0x04
    int nRight;                             // 0x08
    int nBottom;                            // 0x0C
};
struct GridOwner
{
    char aPad00[0x14];
    D2GridRectStrc tRect;                   // 0x14
};
struct D2GridInfoStrc
{
    char aPad00[6];
    unsigned short wFlags;                  // 0x06
    char aPad08[0xC];
    int nBusy;                              // 0x14
};
struct D2GridUnitStrc
{
    char aPad00[0x18];
    unsigned int dwFlags;                   // 0x18
    char aPad1C[4];
    D2GridInfoStrc* pInfo;                  // 0x20
};
struct D2GridCellStrc
{
    int aUnk00[3];                          // 0x00
};
extern int g_0000000141E14BB0;   // 0x0000000141E14BB0
extern int g_0000000141E14BB4;   // 0x0000000141E14BB4
extern int g_0000000141E14BB8;   // 0x0000000141E14BB8
extern int g_0000000141E14BBC;   // 0x0000000141E14BBC
extern int g_0000000141E14BC0;   // 0x0000000141E14BC0
extern D2SeedStrc* g_0000000141E14BD0;   // 0x0000000141E14BD0
extern int g_0000000141E14BD8;   // 0x0000000141E14BD8
extern GridOwner* g_0000000141E14BE0;   // 0x0000000141E14BE0
extern int g_0000000141E14BE8;   // 0x0000000141E14BE8
extern int g_0000000141E14BEC;   // 0x0000000141E14BEC
extern int g_0000000141E14BF0;   // 0x0000000141E14BF0
extern int g_0000000141E14BF4;   // 0x0000000141E14BF4
extern int g_0000000141E14BF8;   // 0x0000000141E14BF8

void sub_00000001401D7C90(D2GridCellStrc* pCells, int nSubX, int nSubY, int nUnk, int bCorners, int nMode);   // 0x00000001401D7C90
void sub_00000001401D82C0(D2GridCellStrc* pCells, int nSubX, int nSubY, int nUnk, int bCorners, int nMode);   // 0x00000001401D82C0
void sub_00000001401D74D0(D2GridCellStrc* pCells, int nX, int nY, int bCorners, int nMode);   // 0x00000001401D74D0
void sub_00000001401D7730(D2GridCellStrc* pCells, int nX, int nY, int nSubX, int nSubY, int nUnk, int bCorners, int nMode);   // 0x00000001401D7730
void sub_00000001405F0A30(D2GridInfoStrc* pInfo, D2GridCellStrc* pCells, int nX, int nY, int nSubX, int nSubY, unsigned char nAlpha, int nMode, int nArg);   // 0x00000001405F0A30
void sub_00000001400C7D30(int nX, int nY, int nFixX, int nFixY);   // 0x00000001400C7D30
void sub_00000001400C7F70(int nX, int nY, int nFixX, int nFixY);   // 0x00000001400C7F70

inline unsigned int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, unsigned int nMax)
{
    const unsigned long long nNext = static_cast<unsigned long long>(pSeed->nLow) * 0x6AC690C5 + pSeed->nHigh;
    pSeed->nLow = static_cast<unsigned int>(nNext);
    pSeed->nHigh = static_cast<unsigned int>(nNext >> 32);
    return static_cast<unsigned int>(nNext) % nMax;
}
inline bool WALL2_IsPointInRect(const D2GridRectStrc* pRect, int nX, int nY)
{
    D2_ASSERT(pRect);
    return nX >= pRect->nLeft && nX < pRect->nRight && nY >= pRect->nTop && nY < pRect->nBottom;
}
inline int Min(int a, int b) { return a < b ? a : b; }
inline int Max(int a, int b) { return a > b ? a : b; }
inline void GRIDLIGHT_ExtendBounds(int nX, int nY)
{
    if (g_0000000141E14BE8)
    {
        g_0000000141E14BEC = Min(nX, g_0000000141E14BEC);
        g_0000000141E14BF0 = Max(nX, g_0000000141E14BF0);
        g_0000000141E14BF4 = Min(nY, g_0000000141E14BF4);
        g_0000000141E14BF8 = Max(nY, g_0000000141E14BF8);
    }
}

// Lights one floor cell of the grid, with a splash or a bubble where the cell is water.
// 0x00000001401D68B0
void sub_00000001401D68B0(void* pUnused, D2GridUnitStrc* pUnit, int nArg, int nX, int nY, int nSubX, int nSubY)
{
    if (pUnit->dwFlags & 0x408)
        return;
    if (!WALL2_IsPointInRect(&g_0000000141E14BE0->tRect, nX, nY))
        return;
    D2GridInfoStrc* const pInfo = pUnit->pInfo;
    if (pInfo->nBusy)
        return;

    D2GridCellStrc aCells[36];
    if (g_0000000141E14BB4)
    {
        if (pInfo->wFlags & 0x100)
            sub_00000001401D7C90(aCells, nSubX, nSubY, 0, g_0000000141E14BD8, g_0000000141E14BB0);
        else
            sub_00000001401D82C0(aCells, nSubX, nSubY, 0, g_0000000141E14BD8, g_0000000141E14BB0);
    }
    else
    {
        if (pInfo->wFlags & 0x100)
            sub_00000001401D74D0(aCells, nX, nY, g_0000000141E14BD8, g_0000000141E14BB0);
        else
            sub_00000001401D7730(aCells, nX, nY, nSubX, nSubY, 0, g_0000000141E14BD8, g_0000000141E14BB0);
    }
    // The callee never reads the 0s: link-time code generation dropped them, so what the original passes isn't known (1.14d: the
    // cell's position on the map and on the screen, and the draw mode).
    sub_00000001405F0A30(pUnit->pInfo, aCells, 0, 0, 0, 0, 0xFF, 0, nArg);

    if (pInfo->wFlags & 2)
    {
        const int nRoll = SEED_RollLimitedRandomNumber(g_0000000141E14BD0, 1000);
        const int nFixX = nSubX << 16;
        const int nFixY = nSubY << 16;
        if (g_0000000141E14BB8 && nRoll < g_0000000141E14BC0)
            sub_00000001400C7D30(nX, nY, nFixX, nFixY);
        if (g_0000000141E14BBC && nRoll < 100)
            sub_00000001400C7F70(nX, nY, nFixX, nFixY);
    }

    pUnit->dwFlags |= 0x20000;
    GRIDLIGHT_ExtendBounds(nSubX, nSubY);
}
