// iblis: std:c++17
struct Tile_1402FE270
{
    int nIndex;                             // 0x00
    int n04;                                // 0x04
};
struct Grid_1402FE270
{
    char pad00[0x18];
    const Tile_1402FE270* pTiles;           // 0x18
    const int* pRows;                       // 0x20

    int GetIndex(int nX, int nY) const { return pTiles[pRows[nY] + (long long)nX].nIndex; }
};
struct Layers_1402FE270
{
    char pad00[0x1C];
    int nFloors;                            // 0x1C
    int nWalls;                             // 0x20
};
// What stands on a tile: a floor or a wall, and which kind.
struct TileFlags
{
    unsigned long long bFloor : 1;
    unsigned long long bWall : 1;
    unsigned long long n2 : 6;
    unsigned long long nKind : 8;
    unsigned long long n10 : 48;

    TileFlags() {}
    TileFlags(int) { *reinterpret_cast<unsigned long long*>(this) = 0; }
};
struct Map_1402FE270
{
    char pad000[0x4C];
    int nSize;                              // 0x04C
    char pad050[0x108];
    const Layers_1402FE270* pLayers;        // 0x158
    char pad160[0xB8];
    const TileFlags* pFloors;               // 0x218
    const int* pFloorRows;                  // 0x220
    char pad228[0x90];
    const TileFlags* pWalls;                // 0x2B8
    const int* pWallRows;                   // 0x2C0
};
struct Rect_1402FE270
{
    int nLeft;                              // 0x00
    int nTop;                               // 0x04
    int nWidth;                             // 0x08
    int nHeight;                            // 0x0C
};
struct Visitor_1402FE270
{
    void* pContext;                         // 0x00
    void* p08;                              // 0x08
    const Grid_1402FE270* pGrid;            // 0x10
    void* p18;                              // 0x18
    int nFirstFloor;                        // 0x20
    unsigned int nSkipFloor;                // 0x24
    void* p28;                              // 0x28
    bool (*pfnFloor)(void* pContext, int nX, int nY);                    // 0x30
    bool (*pfnWall)(unsigned char nLevel, void* pContext, int nX, int nY, int n1, int n2, int n3);   // 0x38
    bool (*pfnTile)(void* pContext, int nX, int nY, int nIndex, unsigned long long nWall, unsigned long long nFloor);   // 0x40
};

inline TileFlags GetWall(const Map_1402FE270* pMap, int nX, int nY)
{
    if (pMap->pLayers->nWalls)
        return pMap->pWalls[pMap->pWallRows[nY] + (long long)nX];
    return TileFlags(0);
}
inline TileFlags GetFloor(const Map_1402FE270* pMap, int nX, int nY)
{
    if (pMap->pLayers->nFloors)
        return pMap->pFloors[pMap->pFloorRows[nY] + (long long)nX];
    return TileFlags(0);
}

// Shows a visitor every tile of a piece of a map; false as soon as one doesn't fit.
// 0x00000001402FE270
bool sub_00000001402FE270(unsigned char nLevel, int nX, int nY, const Visitor_1402FE270* pVisitor, const Rect_1402FE270* pRect, const Map_1402FE270* pMap)
{
    nX -= nX % pMap->nSize;
    nY -= nY % pMap->nSize;
    for (int j = 0; j < pRect->nHeight; ++j)
    {
        for (int i = 0; i < pRect->nWidth; ++i)
        {
            const TileFlags tWall = GetWall(pMap, pRect->nLeft + i, pRect->nTop + j);
            const TileFlags tFloor = GetFloor(pMap, pRect->nLeft + i, pRect->nTop + j);
            const int nTileX = pMap->nSize * i + nX;
            const int nTileY = pMap->nSize * j + nY;
            const int nIndex = pVisitor->pGrid->GetIndex(nTileX, nTileY);
            if (pVisitor->pfnTile)
            {
                if (!pVisitor->pfnTile(pVisitor->pContext, nTileX, nTileY, nIndex, *reinterpret_cast<const unsigned long long*>(&tWall), *reinterpret_cast<const unsigned long long*>(&tFloor)))
                    return false;
            }
            else if (tFloor.bFloor)
            {
                const unsigned int nKind = (unsigned int)tFloor.nKind - 1;
                if (nKind != pVisitor->nSkipFloor && pVisitor->nFirstFloor + nKind != nIndex)
                    return false;
                if (!pVisitor->pfnFloor(pVisitor->pContext, nTileX, nTileY))
                    return false;
            }
            else if (tWall.bWall)
            {
                if (!pVisitor->pfnWall(nLevel, pVisitor->pContext, nTileX, nTileY, 0, 0, 0))
                    return false;
            }
        }
    }
    return true;
}
