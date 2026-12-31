// From Iblis-Codex's DRLGPRESET_SpawnMapRivers (1.14d 0x006663C0, Source/D2Common/DRLG/Preset.cpp).

struct D2DrlgCoordStrc
{
    int nPosX;
    int nPosY;
    int nWidth;
    int nHeight;
};

struct D2DrlgFileStrc
{
    char _unk0x00[0x18];
    int nHeight;                            // +0x18
    char _unk0x1C[0x68 - 0x1C];
    void* pFloorLayer[2];                   // +0x68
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

struct D2LvlPrestTxt
{
    int dwDef;
};

struct D2DrlgMapStrc
{
    int nLevelPrest;                        // +0x00
    int nPickedFile;                        // +0x04
    D2LvlPrestTxt* pLvlPrestTxtRecord;      // +0x08
    D2DrlgFileStrc* ptFile;                 // +0x10
    D2DrlgCoordStrc tCoords;                // +0x18
};

struct D2PoolSystemStrc;

void sub_00000001402A14E0(void* pUnused, D2DrlgMapStrc* pDrlgMap, int nX, int nY, int nIndex);   // 0x00000001402A14E0
// iblis: differs the map is under its own type, which this unit reads
// noalias (non-original): link-time code generation knew that this callee leaves the caller's locals alone.
__declspec(noalias) void DRLGPRESET_AddPresetRiverObjects(D2PoolSystemStrc* pMemPool, D2DrlgMapStrc* pDrlgMap, int nOffsetX, D2DrlgGridStrc* pDrlgGrid);   // 0x00000001402A1580

// Source/D2Common/DRLG/DrlgGrid.cpp, inlined by LTCG
inline void DRLGGRID_AssignCellsOffsetsAndFlags(D2DrlgGridStrc* pDrlgGrid, unsigned long long* pCellPos, D2DrlgCoordStrc* pDrlgCoord, int nWidth, int* pCellFlags)
{
    pDrlgGrid->nWidth = pDrlgCoord->nWidth;
    pDrlgGrid->nHeight = pDrlgCoord->nHeight;
    pDrlgGrid->pCellsFlags = &pCellPos[pDrlgCoord->nPosY * nWidth + pDrlgCoord->nPosX];
    pDrlgGrid->pCellsRowOffsets = pCellFlags;

    int nOffset = 0;
    for (int i = 0; i < pDrlgCoord->nHeight; ++i)
    {
        pCellFlags[i] = nOffset;
        nOffset += nWidth;
    }

    pDrlgGrid->nFlags = 1;
}

// Source/D2Common/DRLG/DrlgGrid.cpp, inlined by LTCG
inline unsigned long long DRLGGRID_GetGridEntry(D2DrlgGridStrc* pDrlgGrid, int nX, int nY)
{
    return (pDrlgGrid->pCellsFlags + pDrlgGrid->pCellsRowOffsets[nY])[nX];
}

__forceinline void DRLGPRESET_SpawnRiver(D2DrlgMapStrc* pDrlgMap, int nX, int nY, D2PoolSystemStrc* pMemPool)
{
    int nSubtileX = nX * 5;
    int nSubtileY = nY * 5;
    const int nEndSubtileY = (nY + pDrlgMap->ptFile->nHeight) * 5;

    while (nSubtileY < nEndSubtileY)
    {
        // The first argument is never read and the original doesn't pass it; its value isn't known.
        sub_00000001402A14E0(nullptr, pDrlgMap, nSubtileX, nSubtileY, 65);
        nSubtileY += 40;
    }
}

// 0x00000001402A1700
void DRLGPRESET_SpawnMapRivers(D2PoolSystemStrc* pMemPool, D2DrlgMapStrc* pDrlgMap)
{
    D2DrlgMapStrc*& pMap = pDrlgMap;   // non-original: read through a reference, which decides its register
    D2DrlgCoordStrc tDrlgCoord;
    D2DrlgGridStrc tDrlgGrid;
    int nCellFlags[256];

    tDrlgGrid.pUnk0x00 = nullptr;
    tDrlgCoord.nPosX = 0;
    tDrlgCoord.nPosY = 0;
    tDrlgCoord.nWidth = pMap->tCoords.nWidth;
    tDrlgCoord.nHeight = pMap->tCoords.nHeight;
    DRLGGRID_AssignCellsOffsetsAndFlags(&tDrlgGrid, (unsigned long long*)pMap->ptFile->pFloorLayer[0], &tDrlgCoord, pMap->tCoords.nWidth + 1, nCellFlags);
    unsigned long long* const pCells = tDrlgGrid.pCellsFlags;   // non-original: see the loop below

    tDrlgCoord.nPosX = pMap->tCoords.nPosX;
    tDrlgCoord.nPosY = pMap->tCoords.nPosY;

    // non-original: an empty loop that leaves no code; it makes the map weigh more in the choice of registers
    if ((int)(long long)pDrlgMap)
    {
        for (int nOnce = 1; nOnce < 2; ++nOnce)
        {
        }
    }

    if (pMap->pLvlPrestTxtRecord->dwDef == 27)
    {
        DRLGPRESET_SpawnRiver(pMap, tDrlgCoord.nPosX - 1 + 1, tDrlgCoord.nPosY, pMemPool);
        DRLGPRESET_AddPresetRiverObjects(nullptr, pMap, -1, &tDrlgGrid);
    }
    else
    {
        for (int nOffsetX = 0; nOffsetX < tDrlgCoord.nWidth; ++nOffsetX)
        {
            // non-original: DRLGGRID_GetGridEntry(&tDrlgGrid, nOffsetX, 0) read through the grid's values as they were set above,
            // since LTCG knew DRLGPRESET_AddPresetRiverObjects leaves the grid alone
            const unsigned long long nGridEntry = (pCells + nCellFlags[0])[nOffsetX];
            if (((unsigned char)(nGridEntry >> 20) & 0x3F) == 2 && (unsigned char)(nGridEntry >> 8) == 24)
            {
                DRLGPRESET_SpawnRiver(pMap, tDrlgCoord.nPosX + nOffsetX + 1, tDrlgCoord.nPosY, pMemPool);
                DRLGPRESET_AddPresetRiverObjects(nullptr, pMap, nOffsetX, &tDrlgGrid);
                nOffsetX += 4;
            }
        }
    }
}
