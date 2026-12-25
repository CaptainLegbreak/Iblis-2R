#include "D2Assert.h"

struct D2LevelStrc
{
    char pad000[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2PresetTile
{
    char pad00[0x20];
    int nFlags;                             // 0x20
    char pad24[4];
    int nId;                                // 0x28
};
struct D2TileGrid
{
    unsigned char nFlags;                   // 0x00
    char pad01[0x47];
    D2PresetTile** ppTiles;                 // 0x48
    int* pRowOffsets;                       // 0x50
    D2PresetTile* pDefault;                 // 0x58
};
struct Coord
{
    int x;                                  // 0x00
    int y;                                  // 0x04
    int w;                              // 0x08
    int h;                             // 0x0C
};
struct Room
{
    char pad000[0x60];
    Coord coord;                            // 0x60
    char pad070[0x90 - 0x70];
    D2LevelStrc* level;                    // 0x90
    char pad098[0xA8 - 0x98];
    D2TileGrid* extra;                      // 0xA8
};
void sub_000000014029E890(Room* room, int oldId, int newId, int flags);   // 0x000000014029E890

__forceinline D2PresetTile* DRLG_GetTile(Room* pRoom, int nX, int nY)
{
    D2TileGrid* pGrid = pRoom->extra;
    D2_ASSERT(pGrid);
    if (pGrid->nFlags & 1)
        return pGrid->pDefault;
    return pGrid->ppTiles[pGrid->pRowOffsets[nY - pRoom->coord.y] + (long long)(nX - pRoom->coord.x)];
}

inline int Right(const Coord* c) { return c->x + c->w; }
inline int Bottom(const Coord* c) { return c->y + c->h; } 
inline bool Contains(const Coord* c, int x, int y) { return x >= c->x && y >= c->y && x <= Right(c) && y <= Bottom(c); }

// Joins the ids of two rooms' tiles that lie at the same place, when both have one, on the same level and with the same flags.
// 0x000000014029E960
void sub_000000014029E960(Room* pRoom, Room* pOther, int nX, int nY)
{
    if (!Contains(&pOther->coord, nX, nY))
        return;
    D2PresetTile* pOtherTile = DRLG_GetTile(pOther, nX, nY);
    D2PresetTile* pTile = DRLG_GetTile(pRoom, nX, nY);
    if (pOtherTile->nId && pTile->nId && pOther->level->nLevelId == pRoom->level->nLevelId && pOtherTile->nId != pTile->nId && pOtherTile->nFlags == pTile->nFlags)
        sub_000000014029E890(pRoom, pTile->nId, pOtherTile->nId, pOtherTile->nFlags);
}
