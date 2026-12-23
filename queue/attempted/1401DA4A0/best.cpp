// Lights the tiles of a cell's upper list: fades a popped tile back in, samples the light grid at the tile's
// corners and draws the tile with those colours.
#include <windows.h>

struct Object_140CA0490;
int sub_00000001405EF580(Object_140CA0490* pObject, int nA, int nB, void* pC, int nD, unsigned char bE);   // 0x00000001405EF580
// iblis: differs the last argument is a tile's alpha here, a byte and not a bool
int sub_00000001405EF3F0(Object_140CA0490* pObject, int nA, int nB, void* pC, int nD);   // 0x00000001405EF3F0

struct D2TileLibraryEntryStrc
{
    unsigned int nLightDirection;                    // 0x00
};
struct D2DrlgTileDataStrc
{
    int nWidth;                             // 0x00
    int nHeight;                            // 0x04
    char unk08[0x10];
    unsigned int dwFlags;                   // 0x18
    char unk1C[4];
    D2TileLibraryEntryStrc* pTile;          // 0x20
    char unk28[0x10];
    unsigned int dwPopFlags;                // 0x38
    unsigned char nAlpha;                   // 0x3C
    char unk3D[3];
    long long nPopTick;                     // 0x40
};
struct D2ViewNodeStrc
{
    int nType;                              // 0x00
    int nX;                                 // 0x04
    int nY;                                 // 0x08
    D2DrlgTileDataStrc* pTileData;          // 0x10
    D2ViewNodeStrc* pNext;                  // 0x18
};
struct D2ViewCellStrc
{
    char unk00[0x30];
    D2ViewNodeStrc* pUpperList;             // 0x30
};
struct D2ViewStrc
{
    int unk00;
    int nLeft;                              // 0x04
    int nTop;                               // 0x08
    char unk0C[0x18];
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
    D2LightOffsetStrc aOffset[6];
};
struct D2LightCellStrc
{
    unsigned char nIntensity;               // 0x00
    unsigned char nRed;                     // 0x01
    unsigned char nGreen;                   // 0x02
    unsigned char nBlue;                    // 0x03
    int unk04;
};
enum { GRID_SIZE = 48 };
extern int g_0000000141A88E00;   // 0x0000000141A88E00
extern int g_0000000141A88E04;   // 0x0000000141A88E04
extern int g_0000000141EC1690;   // 0x0000000141EC1690
extern int gnCellOriginX;   // 0x0000000141ECA2C0
extern int gnCellOriginY;   // 0x0000000141ECA2C4
extern D2LightCellStrc gaLightGrid[GRID_SIZE][GRID_SIZE];   // 0x0000000141EC16B4
extern const int gaLightSampleCounts[];   // 0x0000000141628D68
extern D2LightOffsetsStrc gaLightOffsetsA[];   // 0x00000001419ECC90
extern D2LightOffsetsStrc gaLightOffsetsB[];   // 0x00000001419ECAB0

inline unsigned char Max(unsigned char a, unsigned char b)
{
    return a > b ? a : b;
}
inline int UI_GetPanelSlideMode()
{
    return g_0000000141EC1690;
}
inline int D2GFX_CheckPerspective()
{
    return g_0000000141A88E04 ? g_0000000141A88E00 : 0;
}

inline void SCMD_ReadGridCell(int nX, int nY, unsigned char* pValue0, unsigned char* pValue1, unsigned char* pValue2, unsigned char* pValue3)
{
    int nCellX = (nX >> 3) - gnCellOriginX;
    int nCellY = (nY >> 3) - gnCellOriginY;

    if (nCellX < 0)
    {
        nCellX = 0;
    }
    else if (nCellX > GRID_SIZE - 1)
    {
        nCellX = GRID_SIZE - 1;
    }

    if (nCellY < 0)
    {
        nCellY = 0;
    }
    else if (nCellY > GRID_SIZE - 1)
    {
        nCellY = GRID_SIZE - 1;
    }

    D2LightCellStrc* pCell = &gaLightGrid[nCellY][nCellX];
    *pValue0 = pCell->nIntensity;
    *pValue1 = pCell->nRed;
    *pValue2 = pCell->nGreen;
    *pValue3 = pCell->nBlue;
}

inline D2LightOffsetsStrc* WALL2_GetLightOffsets(D2TileLibraryEntryStrc* pTile, unsigned int* pCount, int bAlternate)
{
    *pCount = gaLightSampleCounts[pTile->nLightDirection];
    if (bAlternate)
        return &gaLightOffsetsA[pTile->nLightDirection];
    return &gaLightOffsetsB[pTile->nLightDirection];
}

// 0x00000001401DA4A0
void WALL2_UpdateTileLights(D2ViewCellStrc* pEntry, D2ViewStrc* pCtx)
{
    if (!pEntry->pUpperList)
        return;

    const int nScreenPanels = UI_GetPanelSlideMode();
    const int bPerspective = D2GFX_CheckPerspective();
    const unsigned int nTick = GetTickCount();
    for (D2ViewNodeStrc* pNode = pEntry->pUpperList; pNode; pNode = pNode->pNext)
    {
        D2DrlgTileDataStrc* pTileData = pNode->pTileData;
        if ((pTileData->dwPopFlags & 4) && nTick >= pTileData->nPopTick)
        {
            pTileData->dwPopFlags &= ~4;
            pTileData->dwFlags |= 8;
        }

        if (pTileData->dwFlags & 0x408)
            continue;

        if (!(pTileData->dwFlags & 0x1C000))
            continue;

        unsigned int nCount;
        D2LightOffsetsStrc* pOffsets = WALL2_GetLightOffsets(pTileData->pTile, &nCount, pTileData->dwPopFlags & 1);
        unsigned int aColor[8];
        const D2LightOffsetStrc* pOffset = pOffsets->aOffset;
        for (unsigned int i = 0; i < nCount; ++i, ++pOffset)
        {
            unsigned char nValue0;
            unsigned char nValue1;
            unsigned char nValue2;
            unsigned char nValue3;
            SCMD_ReadGridCell(pNode->nX + 8 * pOffset->nX, pNode->nY + 8 * pOffset->nY, &nValue0, &nValue1, &nValue2, &nValue3);
            nValue0 = Max(nValue0, 0);
            aColor[i] = (nValue3 << 24) | (nValue2 << 16) | (nValue1 << 8) | nValue0;
        }

        D2TileLibraryEntryStrc* pTile = pTileData->pTile;
        const unsigned char nAlpha = pTileData->nAlpha;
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
            bDrawn = sub_00000001405EF580(reinterpret_cast<Object_140CA0490*>(pTile), nX, nY, aColor, nScreenPanels, nAlpha);
        else
            bDrawn = sub_00000001405EF3F0(reinterpret_cast<Object_140CA0490*>(pTile), nX, nY, aColor, nScreenPanels);

        if (bDrawn)
            pTileData->dwFlags |= 0x20000;
    }
}
