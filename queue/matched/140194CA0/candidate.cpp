#include "D2Assert.h"

// Draws the roof tiles of the visible cells, one roof group after the other, fading the tiles that are changing.
extern "C" __declspec(dllimport) unsigned long long __stdcall GetTickCount64();   // 0x000000014154E448

struct TileRecord_140194CA0
{
    char _unk0x00[0x04];
    unsigned short nHeight;                 // 0x04
};

struct RoofTile_140194CA0
{
    int nPosX;                              // 0x00
    int nPosY;                              // 0x04
    char _unk0x08[0x10];
    unsigned int dwFlags;                   // 0x18
    char _unk0x1C[0x04];
    TileRecord_140194CA0* pTile;            // 0x20
    char _unk0x28[0x10];
    unsigned int dwFade;                    // 0x38
    unsigned char nAlpha;                   // 0x3C
    unsigned char nAlphaFrom;               // 0x3D
    unsigned char nAlphaTo;                 // 0x3E
    char _unk0x3F[0x01];
    long long nFadeEnd;                     // 0x40
};

struct TileNode_140194CA0
{
    char _unk0x00[0x04];
    int nX;                                 // 0x04
    int nY;                                 // 0x08
    char _unk0x0C[0x04];
    RoofTile_140194CA0* pRoof;              // 0x10
    TileNode_140194CA0* pNext;              // 0x18
};

struct Cell_140194CA0
{
    char _unk0x00[0x28];
    TileNode_140194CA0* pTiles;             // 0x28
    char _unk0x30[0x08];
};

struct Rect_140194CA0
{
    int nLeft;                              // 0x00
    int nTop;                               // 0x04
    int nRight;                             // 0x08
    int nBottom;                            // 0x0C
};

struct View_140194CA0
{
    char _unk0x00[0x14];
    Rect_140194CA0 tClip;                   // 0x14
    int nScrollX;                           // 0x24
    int nScrollY;                           // 0x28
    char _unk0x2C[0x17760 - 0x2C];
    Cell_140194CA0* pCells;                 // 0x17760
    char _unk0x17768[0x04];
    int nCells;                             // 0x1776C
};

struct TileLight_140194CA0
{
    long long aData[54];                    // 0x00
};

extern int g_0000000141999C28;   // 0x0000000141999C28
extern int g_0000000141999C2C;   // 0x0000000141999C2C
extern int g_0000000141999C30;   // 0x0000000141999C30
extern int g_0000000141DD23B8;   // 0x0000000141DD23B8

void sub_0000000140195BD0(TileLight_140194CA0* pLight, int nX, int nY, int nHeight, int nGamma, int nMode);   // 0x0000000140195BD0
void sub_00000001401951B0(TileLight_140194CA0* pLight, int nPosX, int nPosY, int nX, int nY, int nHeight, int nGamma,
    int nMode);   // 0x00000001401951B0
void sub_0000000140581C30(TileRecord_140194CA0* pTile, TileLight_140194CA0* pLight, int nPosX, int nPosY, int nX, int nY,
    unsigned char nAlpha, int nGamma, int nUnused);   // 0x0000000140581C30

inline int GetPerspective()
{
    if (g_0000000141999C2C != 0)
        return g_0000000141999C28;
    else
        return 0;
}

inline int GetMode()
{
    return g_0000000141999C30;
}

inline int GetGamma()
{
    return g_0000000141DD23B8;
}

inline int IsInRect(const Rect_140194CA0* pRect, int nX, int nY)
{
    D2_ASSERT(pRect);
    return nX >= pRect->nLeft && nX < pRect->nRight && nY >= pRect->nTop && nY < pRect->nBottom ? 1 : 0;
}

// 0x0000000140194CA0
void sub_0000000140194CA0(View_140194CA0* pView)
{
    long long nNow = GetTickCount64();
    int bPerspective = GetPerspective();
    int nMode = GetMode();
    int nOffsetX = 80 - pView->nScrollX;
    int nOffsetY = -80 - pView->nScrollY;
    int nCells = pView->nCells * pView->nCells;
    int nGamma = GetGamma();
    for (unsigned int nGroup = 1; nGroup <= 4; ++nGroup)
    {
        unsigned int dwGroup = nGroup << 14;
        Cell_140194CA0* pCell = pView->pCells;
        int nLeft = nCells;
        while (nLeft--)
        {
            for (TileNode_140194CA0* pNode = pCell->pTiles; pNode; pNode = pNode->pNext)
            {
                RoofTile_140194CA0* pRoof = pNode->pRoof;
                if ((pRoof->dwFlags & dwGroup) != dwGroup)
                    continue;
                if (pRoof->dwFade & 2)
                {
                    if (nNow >= pRoof->nFadeEnd)
                    {
                        pRoof->dwFade &= ~2u;
                        pRoof->nAlpha = pRoof->nAlphaTo;
                    }
                    else
                    {
                        long long nElapsed = 500 - (pRoof->nFadeEnd - nNow);
                        pRoof->nAlpha = (unsigned char)(pRoof->nAlphaFrom + nElapsed * (pRoof->nAlphaTo - pRoof->nAlphaFrom) / 500);
                    }
                    if (!pRoof->nAlpha)
                        pRoof->dwFlags |= 0x400;
                    else
                        pRoof->dwFlags &= ~0x400u;
                }
                if (pRoof->dwFlags & 0x408)
                    continue;
                int nPosX = pRoof->nPosX + nOffsetX;
                int nPosY = pRoof->nPosY + nOffsetY - pRoof->pTile->nHeight;
                if (!IsInRect(&pView->tClip, nPosX, nPosY))
                    continue;
                int nX = pNode->nX >> 3;
                int nY = pNode->nY >> 3;
                TileLight_140194CA0 tLight;
                if (bPerspective)
                    sub_0000000140195BD0(&tLight, nX, nY, pRoof->pTile->nHeight, nGamma, nMode);
                else
                    sub_00000001401951B0(&tLight, nPosX, nPosY, nX, nY, pRoof->pTile->nHeight, nGamma, nMode);
                // the callee never reads the position, the cell and the gamma, and the link removed them. The debug build
                // passes nPosX, nPosY, nX, nY and nGamma; what this build passed isn't known, the 0s and 1s stand for it
                sub_0000000140581C30(pRoof->pTile, &tLight, 0, 0, 1, 1, pRoof->nAlpha, 1, 0);
                pRoof->dwFlags |= 0x20000;
            }
            ++pCell;
        }
    }
}
