// The tile's value (at +0x28) at sub-tile (nX, nY), found through the room there: 0 without a room, -1 without a tile.
// The tile lookup: the tile at world position (nX, nY) of a room's grid of 5x5 cells: the grid's only tile when it has one,
// otherwise the cell's tile through the row offsets.
#include "D2Assert.h"

struct TileGrid_1401F81F0
{
    unsigned int dwFlags;                   // 0x00
    char _unk0x04[0x44];
    void** ppTiles;                         // 0x48
    int* pRowOffsets;                       // 0x50
    void* pSingle;                          // 0x58
};

struct Room_1401F81F0
{
    char _unk0x00[0x60];
    int nCellX;                             // 0x60
    int nCellY;                             // 0x64
    char _unk0x68[0x40];
    TileGrid_1401F81F0* pGrid;              // 0xA8
};

struct Owner_1401F81F0
{
    char _unk0x00[0x18];
    Room_1401F81F0* pRoom;                  // 0x18
};

inline void* GetTile_1401F8120(Owner_1401F81F0* pOwner, int nX, int nY)
{
    Room_1401F81F0* pRoom = pOwner->pRoom;
    TileGrid_1401F81F0* pGrid = pRoom->pGrid;
    D2_ASSERT(pGrid);
    if (pGrid->dwFlags & 1)
        return pGrid->pSingle;
    long long nRow = pGrid->pRowOffsets[nY / 5 - pRoom->nCellY];
    return pGrid->ppTiles[nRow + (nX / 5 - pRoom->nCellX)];
}

struct D2ActiveRoomStrc;
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* p, int x, int y);   // 0x0000000140255D60

struct Tile_1401F8120
{
    char _unk0x00[0x28];
    int nValue;                             // 0x28
};

// 0x00000001401F8120
int sub_00000001401F8120(D2ActiveRoomStrc* pRoom, int nX, int nY)
{
    D2ActiveRoomStrc* pFound = COLLISION_GetRoomBySubTileCoordinates(pRoom, nX, nY);
    if (!pFound)
        return 0;
    Tile_1401F8120* pTile = (Tile_1401F8120*)GetTile_1401F8120((Owner_1401F81F0*)pFound, nX, nY);
    if (pTile)
        return pTile->nValue;
    return -1;
}
