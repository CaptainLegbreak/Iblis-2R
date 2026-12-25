#include <string.h>
#include "D2Assert.h"
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();

struct Point_140196810
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};
struct Coords_140196810
{
    int nTileX;                             // 0x00
    int nTileY;                             // 0x04
    int nTileWidth;                         // 0x08
    int nTileHeight;                        // 0x0C
    int a10[4];                             // 0x10

    Coords_140196810() {}
};
struct Room_140196810
{
    char pad00[0x80];
    Coords_140196810 tCoords;               // 0x80
};
struct Origin_140196810
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
    char pad08[0x20];
    int nHouse;                             // 0x28
};
struct Tile_140196810
{
    char pad00[0x08];
    int nX;                                 // 0x08
    int nY;                                 // 0x0C
    Origin_140196810* pOrigin;              // 0x10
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
struct Entry_140196810
{
    int nKind;                              // 0x00
    int nX;                                 // 0x04
    int nY;                                 // 0x08
    Tile_140196810* pTile;                  // 0x10
    Entry_140196810* pNext;                 // 0x18
};
struct Pool_140196810
{
    __int64 n00;                            // 0x00000
    Entry_140196810 aEntries[3000];         // 0x00008
    unsigned int nCount;                    // 0x17708

    __forceinline Entry_140196810* Allocate(unsigned int nIndex) { return &aEntries[nIndex]; }
};
struct Cell_140196810
{
    unsigned int dwFlags;                   // 0x00
    char pad04[0x14];
    Entry_140196810* pFirst;                // 0x18
};

extern int g_0000000141C81468;   // 0x0000000141C81468
extern int g_0000000141DEBF7C;   // 0x0000000141DEBF7C
extern int g_0000000141DEBF80;   // 0x0000000141DEBF80
extern int g_0000000141DEBF84;   // 0x0000000141DEBF84

static __forceinline void DUNGEON_GetRoomCoords(Room_140196810* pRoom, Coords_140196810* pCoords)
{
    D2_ASSERT(pCoords);
    if (!pRoom)
        memset(pCoords, 0, sizeof(*pCoords));
    else
        memcpy(pCoords, &pRoom->tCoords, sizeof(*pCoords));
}
static __forceinline int IsWallHidden(Room_140196810* pRoom, Tile_140196810* pTile)
{
    if (!pTile->pOrigin)
        return 0;
    if (pTile->pOrigin->nHouse == g_0000000141DEBF84)
        return 0;
    if (g_0000000141C81468)
    {
        if (g_0000000141DEBF80 < pTile->pOrigin->nX)
            return 1;
        if (g_0000000141DEBF7C < pTile->pOrigin->nY)
            return 1;
        return 0;
    }
    Coords_140196810 tCoords;
    DUNGEON_GetRoomCoords(pRoom, &tCoords);
    const int nX = tCoords.nTileX + pTile->nX * 5;
    const int nY = tCoords.nTileY + pTile->nY * 5;
    const int nPlayerX = g_0000000141DEBF80 * 5;
    const int nPlayerY = g_0000000141DEBF7C * 5;
    if (nPlayerX < nX && nPlayerX > nX - 60)
    {
        switch (pTile->nTileType)
        {
        case 1:
        case 4:
        case 5:
        case 7:
        case 8:
        case 10:
        case 12:
            return 1;
        }
    }
    if (nPlayerY < nY && nPlayerY > nY - 60)
    {
        switch (pTile->nTileType)
        {
        case 2:
        case 3:
        case 6:
        case 7:
        case 9:
        case 11:
        case 12:
            return 1;
        }
    }
    return 0;
}

// Adds a wall tile to the frame's draw list: starts or ends its fade when it stands before the player, places it on the screen and sorts it into its cell's list by layer.
// 0x0000000140196810
void sub_0000000140196810(Pool_140196810* pPool, Cell_140196810* pCell, Tile_140196810* pTile, Room_140196810* pRoom)
{
    if (pTile->nTileType != 0 && pTile->nTileType != 13 && !pTile->bHidden)
        pCell->dwFlags |= 4;
    const unsigned int nIndex = pPool->nCount++;
    if (nIndex >= 3000)
        return;
    const unsigned __int64 nEnd = GetTickCount64() + 500;
    Entry_140196810* const pEntry = pPool->Allocate(nIndex);
    pEntry->nKind = 1;
    pEntry->pTile = pTile;
    pEntry->pNext = nullptr;
    if (!pTile->bHidden)
    {
        if (IsWallHidden(pRoom, pTile))
        {
            if (!(pTile->dwFade & 1))
            {
                pTile->nTarget = 0xFF;
                pTile->nStart = 0x80;
                if (pTile->nAlpha == pTile->nTarget)
                    pTile->nFadeEnd = nEnd;
                else
                    pTile->nFadeEnd = nEnd - (pTile->nTarget - pTile->nAlpha) * 500 / (pTile->nTarget - pTile->nStart);
                pTile->dwFade |= 3;
            }
        }
        else if (pTile->dwFade & 1)
        {
            pTile->nTarget = 0x80;
            pTile->nStart = 0xFF;
            if (pTile->nAlpha == pTile->nTarget)
                pTile->nFadeEnd = nEnd;
            else
                pTile->nFadeEnd = nEnd - (pTile->nAlpha - pTile->nTarget) * 500 / (pTile->nStart - pTile->nTarget);
            pTile->dwFade |= 2;
            pTile->dwFade &= ~1u;
        }
    }
    Coords_140196810 tCoords;
    DUNGEON_GetRoomCoords(pRoom, &tCoords);
    pEntry->nX = (tCoords.nTileX + pTile->nX * 5) << 3;
    pEntry->nY = (tCoords.nTileY + pTile->nY * 5) << 3;
    if (!pCell->pFirst)
    {
        pCell->pFirst = pEntry;
        return;
    }
    Entry_140196810* pPrevious = nullptr;
    const int nLayer = pEntry->pTile->nLayer;
    Entry_140196810* pAt;
    for (pAt = pCell->pFirst; pAt->pNext; pAt = pAt->pNext)
    {
        const int nOther = pAt->pTile->nLayer;
        if (nLayer < nOther)
        {
            pEntry->pNext = pAt;
            if (pPrevious)
                pPrevious->pNext = pEntry;
            else
                pCell->pFirst = pEntry;
            break;
        }
        pPrevious = pAt;
    }
    if (!pAt->pNext)
        pAt->pNext = pEntry;
}
