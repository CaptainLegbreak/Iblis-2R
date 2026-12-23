extern "C" void* memset(void*, int, unsigned long long);
typedef unsigned long long U64;

struct GridHeader
{
    int x;
    int y;
    int width;
    int height;
};

struct Grid
{
    GridHeader header;
    int flags;
    U64* cells;
    int* rows;
    Grid() : header(), flags(0), cells(nullptr), rows(nullptr) {}
};

struct D2DrlgCoordStrc
{
    int nPosX;
    int nPosY;
    int nWidth;
    int nHeight;
};

struct D2LvlPrestTxt
{
    int dwDef;                          // 0x00
    char unk0x04[4];
    int dwPopulate;                     // 0x08
    char unk0x0C[4];
    int dwOutdoors;                     // 0x10
    char unk0x14[0x194];
    unsigned int dwDt1Mask;             // 0x1A8
};

struct D2DrlgMapStrc
{
    char unk0x00[8];
    D2LvlPrestTxt* pLvlPrestTxtRecord;  // 0x08
    char unk0x10[8];
    D2DrlgCoordStrc tCoords;            // 0x18
    void* pVertices;                    // 0x28
    Grid pMapGrid;                      // 0x30
};

struct D2DrlgPresetRoomStrc
{
    int nLevelPrest;                    // 0x00
    char unk0x04[4];
    D2DrlgMapStrc* pMap;                // 0x08
    U64 dwFlags;                        // 0x10
    char unk0x18[0x1B8];
    Grid* pMazeGrid;                    // 0x1D0
};

struct D2DrlgRoomStrc
{
    char unk0x00[0x40];
    D2DrlgPresetRoomStrc* pMaze;        // 0x40
    D2DrlgRoomStrc* pDrlgRoomNext;      // 0x48
    unsigned int dwFlags;               // 0x50
    char unk0x54[0x0C];
    D2DrlgCoordStrc pDrlgCoord;         // 0x60
    char unk0x70[0x10];
    unsigned int dwDT1Mask;             // 0x80
};

struct D2DrlgLevelStrc
{
    char unk0x00[8];
    int nRooms;                         // 0x08
    char unk0x0C[4];
    D2DrlgRoomStrc* pFirstRoomEx;       // 0x10
};

struct Registry_14028B4C0
{
    char unk0x00[0xA8];
    char tRooms[0x18];                  // 0xA8
};

D2DrlgRoomStrc* sub_00000001402C98B0(D2DrlgLevelStrc* pLevel, int nType);   // 0x00000001402C98B0
__declspec(noalias) void sub_00000001402EA720(unsigned char nVersion, D2DrlgLevelStrc* pLevel, Grid* pGrid, U64 nFlags, D2DrlgMapStrc* pDrlgMap, bool bSingleRoom);   // 0x00000001402EA720
Registry_14028B4C0* sub_000000014028B4C0();   // 0x000000014028B4C0
// non-original: noalias, the link knew this append keeps nothing it is given
__declspec(noalias) void sub_00000001402EBC90(void* pRooms, D2DrlgRoomStrc** ppRoom);   // 0x00000001402EBC90

inline U64 Cell(Grid* g, int x, int y)
{
    return g->cells[static_cast<long long>(g->rows[y]) + x];
}

inline void Fill(Grid* g, int width, int height, U64* cells, int* rows)
{
    g->header.width = width;
    g->header.height = height;
    g->cells = cells;
    memset(cells, 0, static_cast<long long>(width * height) * sizeof(U64));
    g->rows = rows;
    int offset = 0;
    for (int i = 0; i < height; ++i)
    {
        rows[i] = offset;
        offset += width;
    }
    g->flags = 0;
}

inline void DRLGROOM_AddRoomExToLevel(D2DrlgLevelStrc* pLevel, D2DrlgRoomStrc* pDrlgRoom)
{
    pDrlgRoom->pDrlgRoomNext = pLevel->pFirstRoomEx;
    ++pLevel->nRooms;
    pLevel->pFirstRoomEx = pDrlgRoom;
}

inline void DRLGROOM_RegisterRoom(D2DrlgRoomStrc* pDrlgRoom)
{
    Registry_14028B4C0* pRegistry = sub_000000014028B4C0();
    D2DrlgRoomStrc* pRegistered = pDrlgRoom;
    sub_00000001402EBC90(pRegistry->tRooms, &pRegistered);
}

inline D2DrlgRoomStrc* DRLGPRESET_InitPresetRoomData(D2DrlgLevelStrc* pLevel, D2DrlgMapStrc* pDrlgMap, D2DrlgCoordStrc* pDrlgCoord, unsigned int dwDT1Mask, unsigned int dwRoomFlags, U64 dwPresetFlags, Grid* pMazeGrid)
{
    struct W_pDrlgRoom_3 { D2DrlgRoomStrc* v; }; W_pDrlgRoom_3 w_pDrlgRoom; w_pDrlgRoom.v = sub_00000001402C98B0(pLevel, 2); D2DrlgRoomStrc*& pDrlgRoom = w_pDrlgRoom.v;
    pDrlgRoom->dwDT1Mask = dwDT1Mask;
    pDrlgRoom->dwFlags |= dwRoomFlags;
    pDrlgRoom->pDrlgCoord.nPosX = pDrlgCoord->nPosX;
    *(decltype(pDrlgRoom->pDrlgCoord.nPosY) volatile*)&pDrlgRoom->pDrlgCoord.nPosY = pDrlgCoord->nPosY;
    pDrlgRoom->pDrlgCoord.nWidth = pDrlgCoord->nWidth;
    pDrlgRoom->pDrlgCoord.nHeight = pDrlgCoord->nHeight;

    D2DrlgPresetRoomStrc* pDrlgPresetRoom = pDrlgRoom->pMaze;
    pDrlgPresetRoom->pMap = pDrlgMap;
    pDrlgPresetRoom->nLevelPrest = pDrlgMap->pLvlPrestTxtRecord->dwDef;
    pDrlgPresetRoom->dwFlags = dwPresetFlags;
    pDrlgPresetRoom->pMazeGrid = pMazeGrid;

    if (pMazeGrid)
    {
        pMazeGrid->header.height |= 1;
    }

    if (!pDrlgPresetRoom->pMap->pLvlPrestTxtRecord->dwPopulate)
    {
        pDrlgRoom->dwFlags |= 0x800000;
    }

    DRLGROOM_AddRoomExToLevel(pLevel, pDrlgRoom);
    DRLGROOM_RegisterRoom(pDrlgRoom);
    return pDrlgRoom;
}

// 0x00000001402EAF30
D2DrlgRoomStrc* DRLGPRESET_BuildArea(unsigned char nVersion, D2DrlgLevelStrc* pLevel, D2DrlgMapStrc* pDrlgMap, U64 nFlags, bool bSingleRoom)
{
    U64 nCellPos[0x400];
    int nCellFlags[0x100];
    Grid tDrlgGrid = {};

    const int nGridWidth = pDrlgMap->tCoords.nWidth / 8 + 1;
    const int nGridHeight = pDrlgMap->tCoords.nHeight / 8 + 1;
    if (pDrlgMap->pLvlPrestTxtRecord->dwOutdoors)
    {
        nFlags |= 0x80000;
    }

    Fill(&tDrlgGrid, nGridWidth, nGridHeight, nCellPos, nCellFlags);
    sub_00000001402EA720(nVersion, pLevel, &tDrlgGrid, nFlags, pDrlgMap, bSingleRoom);

    const unsigned int dwDT1Mask = *(const unsigned int volatile*)&pDrlgMap->pLvlPrestTxtRecord->dwDt1Mask;
    D2DrlgRoomStrc* pDrlgRoom = nullptr;
    if (bSingleRoom)
    {
        const U64 nGridFlags = Cell(&tDrlgGrid, 0, 0);
        struct W_pRoom_8 { D2DrlgRoomStrc* v; }; W_pRoom_8 w_pRoom; w_pRoom.v = sub_00000001402C98B0(pLevel, 2);
        w_pRoom.v->dwFlags |= (unsigned int)nGridFlags;
        w_pRoom.v->dwDT1Mask = dwDT1Mask;
        w_pRoom.v->pDrlgCoord = pDrlgMap->tCoords;

        D2DrlgPresetRoomStrc* pDrlgPresetRoom = w_pRoom.v->pMaze;
        pDrlgPresetRoom->pMap = pDrlgMap;
        pDrlgPresetRoom->nLevelPrest = pDrlgMap->pLvlPrestTxtRecord->dwDef;
        pDrlgPresetRoom->dwFlags = 1;
        pDrlgPresetRoom->pMazeGrid = nullptr;

        if (!pDrlgMap->pLvlPrestTxtRecord->dwPopulate)
        {
            w_pRoom.v->dwFlags |= 0x800000;
        }

        DRLGROOM_AddRoomExToLevel(pLevel, w_pRoom.v);
        DRLGROOM_RegisterRoom(w_pRoom.v);
        return w_pRoom.v;
    }

    const int nXEnd = pDrlgMap->tCoords.nPosX + pDrlgMap->tCoords.nWidth;
    const int nYEnd = pDrlgMap->tCoords.nPosY + pDrlgMap->tCoords.nHeight;
    D2DrlgCoordStrc tDrlgCoord;

    for (int nY = pDrlgMap->tCoords.nPosY, nGridY = 0; nY < nYEnd; nY += 8, ++nGridY)
    {
        for (int nX = pDrlgMap->tCoords.nPosX, nGridX = 0; nX < nXEnd; nX += 8, ++nGridX)
        {
            const int nDeltaToEndX = nXEnd - nX;
            const int nDeltaToEndY = nYEnd - nY;
            tDrlgCoord.nPosX = nX;
            tDrlgCoord.nPosY = nY;
            tDrlgCoord.nWidth = nDeltaToEndX < 8 ? nDeltaToEndX : 8;
            tDrlgCoord.nHeight = nDeltaToEndY < 8 ? nDeltaToEndY : 8;

            Grid* pMazeGrid = pDrlgMap->pVertices ? (Grid*)Cell(&pDrlgMap->pMapGrid, nGridX, nGridY) : nullptr;
            const U64 nGridFlags = Cell(&tDrlgGrid, nGridX, nGridY);
            if (tDrlgCoord.nWidth && tDrlgCoord.nHeight)
            {
                pDrlgRoom = DRLGPRESET_InitPresetRoomData(pLevel, pDrlgMap, &tDrlgCoord, dwDT1Mask, (unsigned int)nGridFlags, 0, pMazeGrid);
            }
        }
    }
    return pDrlgRoom;
}
