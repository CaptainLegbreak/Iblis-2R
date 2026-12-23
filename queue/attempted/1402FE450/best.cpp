typedef unsigned char uint8_t;

struct D2DrlgCoordStrc
{
    int nPosX;
    int nPosY;
    int nWidth;
    int nHeight;
};

struct D2DrlgGridStrc
{
    void* pUnk0x00;                         // +0x00
    int nWidth;                             // +0x08
    int nHeight;                            // +0x0C
    int nFlags;                             // +0x10
    unsigned long long* pCellsFlags;        // +0x18
    int* pCellsRowOffsets;                  // +0x20
};

struct LayerInfo_1402FE450
{
    char _unk0x00[0x1C];
    int bWallLayer;                         // +0x1C
    int bFloorLayer;                        // +0x20
};

struct Room_1402FE450
{
    char _unk0x00[0x4C];
    int nTileSize;                          // +0x4C
    char _unk0x50[0x158 - 0x50];
    LayerInfo_1402FE450* pLayerInfo;        // +0x158
    char _unk0x160[0x200 - 0x160];
    D2DrlgGridStrc tWallGrid;               // +0x200
    char _unk0x228[0x2A0 - 0x228];
    D2DrlgGridStrc tFloorGrid;              // +0x2A0
};

struct Callbacks_1402FE450
{
    void* pContext;                                                                             // +0x00
    char _unk0x08[0x20 - 0x08];
    int nBaseStyle;                                                                             // +0x20
    int nSkipStyle;                                                                             // +0x24
    char _unk0x28[0x48 - 0x28];
    int (*pfnGetStyle)(void* pContext, int nType, int nStyle);                                  // +0x48
    void (*pfnFloorEx)(void* pContext, int nX, int nY);                                         // +0x50
    void (*pfnFloor)(void* pContext, int nX, int nY);                                           // +0x58
    void (*pfnWall)(uint8_t nVersion, void* pContext, int nX, int nY, int nStyle, int nUnused, bool bFlag);   // +0x60
};

inline unsigned long long DRLGGRID_GetGridEntry(D2DrlgGridStrc* pDrlgGrid, int nX, int nY)
{
    return (pDrlgGrid->pCellsFlags + pDrlgGrid->pCellsRowOffsets[nY])[nX];
}

// 0x00000001402FE450
void sub_00000001402FE450(uint8_t nVersion, int nX, int nY, Callbacks_1402FE450* pCallbacks, D2DrlgCoordStrc* pCoord, Room_1402FE450* pRoom, int nOffsetX)
{
    nX -= nX % pRoom->nTileSize;
    nY -= nY % pRoom->nTileSize;
    void* pContext = pCallbacks->pContext;

    const int nGridX = pCoord->nPosX + nOffsetX;
    const int nGridY = pCoord->nPosY;
    for (int j = 0; j < pCoord->nHeight; ++j)
    {
        for (int i = 0; i < pCoord->nWidth; ++i)
        {
            const unsigned long long nWall = pRoom->pLayerInfo->bWallLayer ? DRLGGRID_GetGridEntry(&pRoom->tWallGrid, nGridX + i, nGridY + j) : 0;
            const unsigned long long nFloor = pRoom->pLayerInfo->bFloorLayer ? DRLGGRID_GetGridEntry(&pRoom->tFloorGrid, nGridX + i, nGridY + j) : 0;
            const int nSubX = nX + pRoom->nTileSize * i;
            const int nSubY = nY + pRoom->nTileSize * j;

            if (nWall & 1)
            {
                const int nStyle = (uint8_t)(nWall >> 8);
                const int nStyleIndex = nStyle - 1;
                int nResult;
                if (pCallbacks->pfnGetStyle)
                {
                    nResult = pCallbacks->pfnGetStyle(pContext, (nWall >> 20) & 0x3F, nStyle);
                }
                else
                {
                    nResult = pCallbacks->nBaseStyle + nStyleIndex;
                }

                if (nResult != -5 && nStyleIndex != pCallbacks->nSkipStyle)
                {
                    pCallbacks->pfnWall(nVersion, pContext, nSubX, nSubY, nResult, 0, true);
                }
            }
            else if (nFloor & 2)
            {
                pCallbacks->pfnFloorEx(pContext, nSubX, nSubY);
            }
            else
            {
                pCallbacks->pfnFloor(pContext, nSubX, nSubY);
            }
        }
    }
}
