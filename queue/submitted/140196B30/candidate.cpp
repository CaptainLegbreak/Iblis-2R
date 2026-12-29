#include <string.h>
#include "D2Assert.h"

struct Point_140196B30
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};
struct Coords_140196B30
{
    int nTileX;                             // 0x00
    int nTileY;                             // 0x04
    int nTileWidth;                         // 0x08
    int nTileHeight;                        // 0x0C
    int a10[4];                             // 0x10

    Coords_140196B30() {}
};
struct Room_140196B30
{
    char pad00[0x80];
    Coords_140196B30 tCoords;               // 0x80
};
struct Origin_140196B30
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
    char pad08[0x20];
    int nHouse;                             // 0x28
};
struct Tile_140196B30
{
    char pad00[0x08];
    int nX;                                 // 0x08
    int nY;                                 // 0x0C
    Origin_140196B30* pOrigin;              // 0x10
    unsigned int bVisible : 2;              // 0x18
    unsigned int bHidden : 1;
    unsigned int nPad : 11;
    unsigned int nLayer : 3;
    unsigned int nRest : 15;
    char pad1C[0x0C];
    int nTileType;                          // 0x28
    char pad2C[0x0C];
    unsigned int dwFade;                    // 0x38
    unsigned char nAlpha;                   // 0x3C
    unsigned char nTarget;                  // 0x3D
    unsigned char nStart;                   // 0x3E
    unsigned __int64 nFadeEnd;              // 0x40
};
struct Entry_140196B30
{
    int nKind;                              // 0x00
    int nX;                                 // 0x04
    int nY;                                 // 0x08
    Tile_140196B30* pTile;                  // 0x10
    Entry_140196B30* pNext;                 // 0x18
};
struct Pool_140196B30
{
    unsigned int dwFlags;                   // 0x00000
    Entry_140196B30 aEntries[3000];         // 0x00008
    unsigned int nCount;                    // 0x17708

    
};
struct Cell_140196B30
{
    unsigned int dwFlags;                   // 0x00
    char pad04[0x14];
    Entry_140196B30* pFirst;                // 0x18
};

static __forceinline void DUNGEON_GetRoomCoords(Room_140196B30* pRoom, Coords_140196B30* pCoords)
{
    D2_ASSERT(pCoords);
    if (!pRoom)
        memset(pCoords, 0, sizeof(*pCoords));
    else
        memcpy(pCoords, &pRoom->tCoords, sizeof(*pCoords));
}
struct List_140196B30
{
    char pad00[0x10];
    Entry_140196B30* pFirst;                // 0x10
};

// Puts a wall tile at the end of a list, with its place in the world; nothing when the pool is used up.
// 0x0000000140196B30
void sub_0000000140196B30(Pool_140196B30* pPool, List_140196B30* pList, Tile_140196B30* pTile, Room_140196B30* pRoom)
{
    const unsigned int nIndex = pPool->nCount++;
    if (nIndex >= 3000)
        return;
    Entry_140196B30* const pEntry = &pPool->aEntries[nIndex];
    pEntry->nKind = 1;
    pEntry->pTile = pTile;
    pEntry->pNext = nullptr;
    Coords_140196B30 tCoords;
    DUNGEON_GetRoomCoords(pRoom, &tCoords);
    pEntry->nX = (tCoords.nTileX + pTile->nX * 5) * 8;
    pEntry->nY = (tCoords.nTileY + pTile->nY * 5) * 8;
    pPool->dwFlags |= 8;
    if (!pList->pFirst)
        pList->pFirst = pEntry;
    else
    {
        Entry_140196B30* pLast = pList->pFirst;
        while (pLast->pNext)
            pLast = pLast->pNext;
        pLast->pNext = pEntry;
    }
}
