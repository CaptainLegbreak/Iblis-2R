// Returns the tile at world position (nX, nY) of a room's grid of 5x5 cells: the grid's only tile when it has one,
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

static __forceinline void* Body_sub_00000001401F81F0(Owner_1401F81F0* pOwner, int nX, int nY) {
    Room_1401F81F0* pRoom = pOwner->pRoom;
    TileGrid_1401F81F0* pGrid = pRoom->pGrid;
    D2_ASSERT(pGrid);
    if (pGrid->dwFlags & 1)
        return pGrid->pSingle;
    long long nRow = pGrid->pRowOffsets[nY / 5 - pRoom->nCellY];
    return pGrid->ppTiles[nRow + (nX / 5 - pRoom->nCellX)];
}
// 0x00000001401F81F0
void* sub_00000001401F81F0(Owner_1401F81F0* pOwner, int nX, int nY)
{ return Body_sub_00000001401F81F0(pOwner, nX, nY); }
