// WALL2_UpdateFadingTileLights (Iblis-Codex 0x004DF1C0, Source/D2Client/Unknown_004DF4B0.cpp): fades the wall tiles of one
// cell of the view that are on their way in or out, and draws them with the light of their surroundings.
#include "D2Assert.h"

extern "C" __declspec(dllimport) unsigned long long GetTickCount64();

struct D2TileTypeStrc
{
    unsigned int nType;                     // 0x00
};

struct D2DrlgTileDataStrc
{
    int nWidth;                             // 0x00
    int nHeight;                            // 0x04
    char _unk0x008[0x18 - 0x08];
    unsigned int dwFlags;                   // 0x18
    D2TileTypeStrc* pTile;                  // 0x20
    int nTileType;                          // 0x28
    char _unk0x02C[0x38 - 0x2C];
    unsigned int dwPopFlags;                // 0x38
    unsigned char nRed;                     // 0x3C: how much of the tile shows
    unsigned char nGreen;                   // 0x3D: how much showed when the fade began
    unsigned char nBlue;                    // 0x3E: how much shows when it ends
    long long nPopTick;                     // 0x40
};

struct D2ViewNodeStrc
{
    char _unk0x000[0x04];
    int nX;                                 // 0x04
    int nY;                                 // 0x08
    D2DrlgTileDataStrc* pTileData;          // 0x10
    D2ViewNodeStrc* pNext;                  // 0x18
};

struct D2ViewCellStrc
{
    char _unk0x000[0x18];
    D2ViewNodeStrc* pWallList;              // 0x18
};

struct D2ViewStrc
{
    char _unk0x000[0x04];
    int nLeft;                              // 0x04
    int nTop;                               // 0x08
    char _unk0x00C[0x24 - 0x0C];
    int nPosX;                              // 0x24
    int nPosY;                              // 0x28
};

struct D2LightOffsetStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};

struct D2LightOffsetsStrc
{
    D2LightOffsetStrc aOffset[6];           // 0x00
};

struct D2GfxLightStrc
{
    unsigned int aColor[8];
};

struct D2LightCellStrc
{
    unsigned int dwUnknown;                 // 0x00
    unsigned char nValue0;                  // 0x04
    unsigned char nValue1;                  // 0x05
    unsigned char nValue2;                  // 0x06
    unsigned char nValue3;                  // 0x07
};

struct D2LightRowStrc
{
    D2LightCellStrc aCells[48];
};

extern int g_0000000141DD23B8;   // 0x0000000141DD23B8
extern int g_0000000141999C2C;   // 0x0000000141999C2C
extern int g_0000000141999C28;   // 0x0000000141999C28
static const int g_aLightCounts_14156C7B8[12] = { 0, 6, 6, 6, 6, 6, 6, 6, 6, 6, 0, 0 };   // 0x000000014156C7B8
extern D2LightOffsetsStrc g_00000001418FDA40[];   // 0x00000001418FDA40
extern D2LightOffsetsStrc g_00000001418FDC20[];   // 0x00000001418FDC20
extern int g_0000000141DDAFE0;   // 0x0000000141DDAFE0
extern int g_0000000141DDAFE4;   // 0x0000000141DDAFE4
D2LightRowStrc g_0000000141DD23E0[48];   // 0x0000000141DD23E0
int sub_0000000140580780(D2TileTypeStrc* pTile, int nX, int nY, D2GfxLightStrc* pLight, int nScreenPanels, bool bAlpha);   // 0x0000000140580780
int sub_00000001405805F0(D2TileTypeStrc* pTile, int nX, int nY, D2GfxLightStrc* pLight, int nScreenPanels);   // 0x00000001405805F0

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
inline int D2GFX_CheckPerspective() { return g_0000000141999C2C ? g_0000000141999C28 : 0; }

inline D2LightOffsetsStrc* WALL2_GetLightOffsets(const D2TileTypeStrc* pTile, unsigned int* pCount, int bSecond)
{
    *pCount = g_aLightCounts_14156C7B8[pTile->nType];
    return bSecond ? &g_00000001418FDC20[pTile->nType] : &g_00000001418FDA40[pTile->nType];
}

inline int ClampCell(int n) { return n < 0 ? 0 : n > 47 ? 47 : n; }

inline void SCMD_ReadGridCell(int nX, int nY, unsigned char* p0, unsigned char* p1, unsigned char* p2, unsigned char* p3)
{
    const int nCellX = ClampCell((nX >> 3) - g_0000000141DDAFE0);
    const int nCellY = ClampCell((nY >> 3) - g_0000000141DDAFE4);
    const D2LightCellStrc* pCell = &g_0000000141DD23E0[nCellY].aCells[nCellX];
    *p0 = pCell->nValue0;
    *p1 = pCell->nValue1;
    *p2 = pCell->nValue2;
    *p3 = pCell->nValue3;
}

// 0x0000000140197CE0
void sub_0000000140197CE0(D2ViewCellStrc* pEntry, unsigned int nPass, D2ViewStrc* pCtx)
{
    const int nScreenPanels = g_0000000141DD23B8;
    const int bPerspective = D2GFX_CheckPerspective();
    const long long nTick = GetTickCount64();
    D2_ASSERT(nPass <= 1);
    for (D2ViewNodeStrc* pNode = pEntry->pWallList; pNode; pNode = pNode->pNext)
    {
        D2DrlgTileDataStrc* pTileData = pNode->pTileData;
        D2_ASSERT(pTileData->nTileType != 15);

        if (pTileData->dwPopFlags & 2)
        {
            unsigned char nAlpha = pTileData->nBlue;
            if (nTick < pTileData->nPopTick)
                nAlpha = (unsigned char)(pTileData->nGreen + (pTileData->nBlue - pTileData->nGreen) * (nTick - pTileData->nPopTick + 500) / 500);
            else
                pTileData->dwPopFlags &= ~2;
            pTileData->nRed = nAlpha;
            if (!nAlpha)
                pTileData->dwFlags |= 0x400;
            else
                pTileData->dwFlags &= ~0x400;
        }

        if ((pTileData->dwPopFlags & 4) && nTick >= pTileData->nPopTick)
        {
            pTileData->dwPopFlags &= ~4;
            pTileData->dwFlags |= 8;
        }

        if (pTileData->dwFlags & 0x408)
            continue;
        if (nPass == ((pTileData->dwFlags & 0x1C000) != 0))
            continue;

        unsigned int nLights;
        const D2LightOffsetsStrc* pOffsets = WALL2_GetLightOffsets(pTileData->pTile, &nLights, pTileData->dwPopFlags & 1);
        D2GfxLightStrc tLight;
        for (unsigned int i = 0; i < nLights; ++i)
        {
            unsigned char nValue0;
            unsigned char nValue1;
            unsigned char nValue2;
            unsigned char nValue3;
            SCMD_ReadGridCell(pNode->nX + 8 * pOffsets->aOffset[i].nX, pNode->nY + 8 * pOffsets->aOffset[i].nY, &nValue0, &nValue1, &nValue2, &nValue3);
            nValue0 = nValue0 > 0 ? nValue0 : 0;
            tLight.aColor[i] = (nValue3 << 24) | (nValue2 << 16) | (nValue1 << 8) | nValue0;
        }

        const unsigned char nAlpha = pTileData->nRed;
        int nX;
        int nY;
        if (bPerspective)
        {
            nX = pNode->nX;
            nY = pNode->nY;
        }
        else
        {
            nX = pCtx->nLeft - pCtx->nPosX + pTileData->nWidth;
            nY = pCtx->nTop - pCtx->nPosY + pTileData->nHeight;
        }

        int bDrawn;
        if (nAlpha != 0xFF)
            bDrawn = sub_0000000140580780(pTileData->pTile, nX, nY, &tLight, nScreenPanels, (const bool&)nAlpha);
        else
            bDrawn = sub_00000001405805F0(pTileData->pTile, nX, nY, &tLight, nScreenPanels);
        if (bDrawn)
            pTileData->dwFlags |= 0x20000;
    }
}
