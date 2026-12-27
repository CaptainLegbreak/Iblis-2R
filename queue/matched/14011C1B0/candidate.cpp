#include <string.h>
#include "D2Assert.h"

struct D2DrlgCoordsStrc
{
    int nSubtileX;                          // 0x00
    int nSubtileY;                          // 0x04
    int nSubtileWidth;                      // 0x08
    int nSubtileHeight;                     // 0x0C
    int nTileX;                             // 0x10
    int nTileY;                             // 0x14
    int nTileWidth;                         // 0x18
    int nTileHeight;                        // 0x1C
};
struct D2DrlgTileDataStrc
{
    char p000[0x8];
    int nPosX;                              // 0x08
    int nPosY;                              // 0x0C
    char p010[0x38];
};
struct D2DrlgRoomTilesStrc
{
    char p000[0x20];
    D2DrlgTileDataStrc* pFloorTiles;        // 0x20
    int nFloors;                            // 0x28
};
struct D2ActiveRoomStrc
{
    char p000[0x8];
    D2DrlgRoomTilesStrc* pRoomTiles;        // 0x08
    char p010[0x70];
    D2DrlgCoordsStrc tCoords;               // 0x80
};

inline void DUNGEON_GetRoomCoordinates(const D2ActiveRoomStrc* pRoom, D2DrlgCoordsStrc* pCoords)
{
    D2_ASSERT(pCoords);
    if (!pRoom)
    {
        memset(pCoords, 0, sizeof(*pCoords));
        return;
    }
    memcpy(pCoords, &pRoom->tCoords, sizeof(*pCoords));
}

inline D2DrlgTileDataStrc* DUNGEON_GetFloorTiles(const D2ActiveRoomStrc* pRoom, int* pFloors)
{
    if (!pRoom || !pRoom->pRoomTiles)
    {
        *pFloors = 0;
        return nullptr;
    }
    *pFloors = pRoom->pRoomTiles->nFloors;
    return pRoom->pRoomTiles->pFloorTiles;
}

// The floor tile of a room at a place given in subtiles.
// 0x000000014011C1B0
D2DrlgTileDataStrc* UNITSND_FindFloorTileAt(D2ActiveRoomStrc* pRoom, int nX, int nY)
{
    D2DrlgCoordsStrc tCoords;
    DUNGEON_GetRoomCoordinates(pRoom, &tCoords);
    const int nTileX = (nX - tCoords.nSubtileX) / 5;
    const int nTileY = (nY - tCoords.nSubtileY) / 5;
    int nFloors;
    D2DrlgTileDataStrc* pTiles = DUNGEON_GetFloorTiles(pRoom, &nFloors);
    for (unsigned int i = 0; i < static_cast<unsigned int>(nFloors); ++i)
    {
        D2DrlgTileDataStrc* pTile = &pTiles[i];
        if (pTile->nPosX == nTileX && pTile->nPosY == nTileY)
            return pTile;
    }
    return nullptr;
}
