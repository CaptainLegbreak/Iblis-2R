// Iblis-Codex's DRLGTILESUB_TestSubstGroupTiles (1.14d 0x0066FE00, Source/D2Common/DRLG/TileSub.cpp), D2R form.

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

struct D2DrlgSubstGroupStrc
{
    D2DrlgCoordStrc tBox;                   // +0x00
};

struct LayerInfo_1402FF2F0
{
    char _unk0x00[0x1C];
    int bWallLayer;                         // +0x1C
    int bFloorLayer;                        // +0x20
};

struct D2LvlSubTxt
{
    char _unk0x00[0x158];
    LayerInfo_1402FF2F0* pLayerInfo;        // +0x158
    D2DrlgGridStrc tTileTypeGrid;           // +0x160
    char _unk0x188[0x200 - 0x188];
    D2DrlgGridStrc tWallGrid;               // +0x200
    char _unk0x228[0x2A0 - 0x228];
    D2DrlgGridStrc tFloorGrid;              // +0x2A0
};

struct D2DrlgOutdoorRoomStrc
{
    D2DrlgGridStrc pTileTypeGrid;           // +0x00
};

struct D2UnkOutdoorStrc2
{
    char _unk0x00[0x08];
    D2DrlgOutdoorRoomStrc* pOutdoorRooms[4];    // +0x08
    D2DrlgGridStrc* pWallsGrids[4];             // +0x28
    D2DrlgGridStrc* pFloorGrid;                 // +0x48
};

// Source/D2Common/DRLG/DrlgGrid.cpp, inlined by LTCG
inline unsigned long long DRLGGRID_GetGridEntry(D2DrlgGridStrc* pDrlgGrid, int nX, int nY)
{
    return (pDrlgGrid->pCellsFlags + pDrlgGrid->pCellsRowOffsets[nY])[nX];
}

inline unsigned long long DRLGTILESUB_GetFloorGridEntry(D2LvlSubTxt* pLvlSubTxtRecord, int nX, int nY)
{
    if (pLvlSubTxtRecord->pLayerInfo->bFloorLayer)
    {
        return DRLGGRID_GetGridEntry(&pLvlSubTxtRecord->tFloorGrid, nX, nY);
    }
    return 0;
}

inline unsigned long long DRLGTILESUB_GetFirstWallGridEntry(D2LvlSubTxt* pLvlSubTxtRecord, int nX, int nY)
{
    if (pLvlSubTxtRecord->pLayerInfo->bWallLayer)
    {
        return DRLGGRID_GetGridEntry(&pLvlSubTxtRecord->tWallGrid, nX, nY);
    }
    return 0;
}

// 0x00000001402FF2F0
bool DRLGTILESUB_TestSubstGroupTiles(int nX, int nY, D2UnkOutdoorStrc2* pOutdoor, D2DrlgSubstGroupStrc* pSubstGroup, D2LvlSubTxt* pLvlSubTxtRecord)
{
    for (int j = 0; j < pSubstGroup->tBox.nHeight; ++j)
    {
        for (int i = 0; i < pSubstGroup->tBox.nWidth; ++i)
        {
            const int nTileType = (int)DRLGGRID_GetGridEntry(&pLvlSubTxtRecord->tTileTypeGrid, i + pSubstGroup->tBox.nPosX, j + pSubstGroup->tBox.nPosY);
            if (nTileType != (int)DRLGGRID_GetGridEntry(&pOutdoor->pOutdoorRooms[0]->pTileTypeGrid, i + nX, j + nY))
            {
                return false;
            }

            const unsigned long long nFloorFlags1 = DRLGTILESUB_GetFloorGridEntry(pLvlSubTxtRecord, i + pSubstGroup->tBox.nPosX, j + pSubstGroup->tBox.nPosY);
            if (nFloorFlags1 & 2)
            {
                const unsigned long long nFloorFlags2 = DRLGGRID_GetGridEntry(pOutdoor->pFloorGrid, i + nX, j + nY);
                if (!(nFloorFlags2 & 2))
                {
                    return false;
                }

                if ((nFloorFlags1 ^ nFloorFlags2) & 0x3F0FF00)
                {
                    return false;
                }
            }

            const unsigned long long nWallFlags1 = DRLGTILESUB_GetFirstWallGridEntry(pLvlSubTxtRecord, i + pSubstGroup->tBox.nPosX, j + pSubstGroup->tBox.nPosY);
            if (nWallFlags1 & 1)
            {
                const unsigned long long nWallFlags2 = DRLGGRID_GetGridEntry(pOutdoor->pWallsGrids[0], i + nX, j + nY);
                if (!(nWallFlags2 & 1))
                {
                    return false;
                }

                if ((nWallFlags1 ^ nWallFlags2) & 0x3F0FF00)
                {
                    return false;
                }
            }
        }
    }

    return true;
}
