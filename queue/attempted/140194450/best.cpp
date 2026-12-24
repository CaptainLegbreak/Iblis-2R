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
extern int g_0000000141D25930;   // 0x0000000141D25930
extern int g_0000000141D25934;   // 0x0000000141D25934
extern int g_0000000141D25938;   // 0x0000000141D25938
extern int g_0000000141D2593C;   // 0x0000000141D2593C
extern int g_0000000141D25940;   // 0x0000000141D25940
extern D2SeedStrc* g_0000000141D25950;   // 0x0000000141D25950
extern int g_0000000141D25958;   // 0x0000000141D25958
extern GridOwner* g_0000000141D25960;   // 0x0000000141D25960
extern int g_0000000141D25968;   // 0x0000000141D25968
extern int g_0000000141D2596C;   // 0x0000000141D2596C
extern int g_0000000141D25970;   // 0x0000000141D25970
extern int g_0000000141D25974;   // 0x0000000141D25974
extern int g_0000000141D25978;   // 0x0000000141D25978

void sub_00000001401955A0(D2GridCellStrc* pCells, int nSubX, int nSubY, int nUnk, int bCorners, int nMode);   // 0x00000001401955A0
void sub_0000000140195BD0(D2GridCellStrc* pCells, int nSubX, int nSubY, int nUnk, int bCorners, int nMode);   // 0x0000000140195BD0
void sub_0000000140194F50(D2GridCellStrc* pCells, int nX, int nY, int bCorners, int nMode);   // 0x0000000140194F50
void sub_00000001401951B0(D2GridCellStrc* pCells, int nX, int nY, int nSubX, int nSubY, int nUnk, int bCorners, int nMode);   // 0x00000001401951B0
void sub_0000000140581C30(D2GridInfoStrc* pInfo, D2GridCellStrc* pCells, int nX, int nY, int nSubX, int nSubY, unsigned char nAlpha, int nMode, int nArg);   // 0x0000000140581C30
void sub_00000001400B08B0(int nX, int nY, int nFixX, int nFixY);   // 0x00000001400B08B0
void sub_00000001400B0AF0(int nX, int nY, int nFixX, int nFixY);   // 0x00000001400B0AF0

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
    if (g_0000000141D25968)
    {
        g_0000000141D2596C = Min(nX, g_0000000141D2596C);
        g_0000000141D25970 = Max(nX, g_0000000141D25970);
        g_0000000141D25974 = Min(nY, g_0000000141D25974);
        g_0000000141D25978 = Max(nY, g_0000000141D25978);
    }
}

// Lights one floor cell of the grid, with a splash or a bubble where the cell is water.
// 0x0000000140194450
void sub_0000000140194450(void* pUnused, D2GridUnitStrc* pUnit, int nArg, int nX, int nY, int nSubX, int nSubY)
{
    if (pUnit->dwFlags & 0x408)
        return;
    if (!WALL2_IsPointInRect(&g_0000000141D25960->tRect, nX, nY))
        return;
    D2GridInfoStrc* const pInfo = pUnit->pInfo;
    if (pInfo->nBusy)
        return;

    D2GridCellStrc aCells[36];
    if (g_0000000141D25934)
    {
        if (pInfo->wFlags & 0x100)
            sub_00000001401955A0(aCells, nSubX, nSubY, 0, g_0000000141D25958, g_0000000141D25930);
        else
            sub_0000000140195BD0(aCells, nSubX, nSubY, 0, g_0000000141D25958, g_0000000141D25930);
    }
    else
    {
        if (pInfo->wFlags & 0x100)
            sub_0000000140194F50(aCells, nX, nY, g_0000000141D25958, g_0000000141D25930);
        else
            sub_00000001401951B0(aCells, nX, nY, nSubX, nSubY, 0, g_0000000141D25958, g_0000000141D25930);
    }
    // The callee never reads the 0s: link-time code generation dropped them, so what the original passes isn't known (1.14d: the
    // cell's position on the map and on the screen, and the draw mode).
    sub_0000000140581C30(pUnit->pInfo, aCells, 0, 0, 0, 0, 0xFF, 0, nArg);

    if (pInfo->wFlags & 2)
    {
        const int nRoll = SEED_RollLimitedRandomNumber(g_0000000141D25950, 1000);
        const int nFixX = nSubX << 16;
        const int nFixY = nSubY << 16;
        if (g_0000000141D25938 && nRoll < g_0000000141D25940)
            sub_00000001400B08B0(nX, nY, nFixX, nFixY);
        if (g_0000000141D2593C && nRoll < 100)
            sub_00000001400B0AF0(nX, nY, nFixX, nFixY);
    }

    pUnit->dwFlags |= 0x20000;
    GRIDLIGHT_ExtendBounds(nSubX, nSubY);
}
