#include "D2Assert.h"
// Lights or fades the tiles of a room that lie in or next to a rectangle: those shown for the unit's presence at once, the
// others, of one kind, over half a second.
struct TileKind_1402EB4D0
{
    char unk0x00[0x18];
    int nId;                                // 0x18
};
struct Tile_1402EB4D0
{
    char unk0x00[8];
    int nX;                                 // 0x08
    int nY;                                 // 0x0C
    char unk0x10[8];
    unsigned int dwFlags;                   // 0x18
    TileKind_1402EB4D0* pKind;              // 0x20
    char unk0x28[0x10];
    unsigned int dwState;                   // 0x38
    unsigned char nAlpha;                   // 0x3C
    unsigned char nFrom;                    // 0x3D
    unsigned char nTo;                      // 0x3E
    char unk0x3F[1];
    unsigned long long nTime;               // 0x40
};
struct Tiles_1402EB4D0
{
    char unk0x00[0x20];
    Tile_1402EB4D0* pTiles;                 // 0x20
    unsigned long long nTiles;              // 0x28
};
struct Room_1402EB4D0
{
    char unk0x00[0x60];
    int nX;                                 // 0x60
    int nY;                                 // 0x64
    char unk0x68[0x20];
    Tiles_1402EB4D0* pTiles;                // 0x88
};
struct Rect_1402EB4D0
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
    int nWidth;                             // 0x08
    int nHeight;                            // 0x0C

    __forceinline bool Contains(int x, int y) const { return x >= nX && y >= nY && x < nX + nWidth && y < nY + nHeight; }
};

static __forceinline bool IsNear(const Rect_1402EB4D0& t, const Room_1402EB4D0* pRoom, const Tile_1402EB4D0* pTile)
{
    const int x = pTile->nX + pRoom->nX;
    const int y = pTile->nY + pRoom->nY;
    return x >= t.nX && y >= t.nY && x < t.nX + t.nWidth && y < t.nY + t.nHeight;
}

// 0x00000001402EB4D0
void sub_00000001402EB4D0(Room_1402EB4D0* pRoom, int nKind, const Rect_1402EB4D0* pRect, unsigned long long nTime, int bHide)
{
    D2_ASSERT(pRoom->pTiles);
    Rect_1402EB4D0 tArea;
    tArea.nX = pRect->nX - 1;
    tArea.nY = pRect->nY - 1;
    tArea.nWidth = pRect->nWidth + 2;
    tArea.nHeight = pRect->nHeight + 2;
    Tile_1402EB4D0* const pEnd = pRoom->pTiles->pTiles + pRoom->pTiles->nTiles;
    for (Tile_1402EB4D0* pTile = pRoom->pTiles->pTiles; pTile != pEnd; ++pTile)
    {
        if ((pTile->dwFlags & 0x200) && IsNear(tArea, pRoom, pTile))
        {
            if (bHide)
            {
                pTile->dwState |= 4;
                pTile->nTime = nTime;
            }
            else
            {
                pTile->dwFlags &= ~8;
                pTile->dwState &= ~4;
            }
        }
        else if (!(pTile->dwFlags & 0x100) && pTile->pKind->nId == nKind && IsNear(tArea, pRoom, pTile))
        {
            pTile->dwState |= 2;
            if (bHide)
            {
                pTile->nFrom = 0;
                pTile->nTo = 0xFF;
                if (pTile->nAlpha == 0)
                    pTile->nTime = nTime;
                else
                    pTile->nTime = nTime - pTile->nAlpha * 500 / 255;
            }
            else
            {
                pTile->nFrom = 0xFF;
                pTile->nTo = 0;
                if (pTile->nAlpha == 0xFF)
                    pTile->nTime = nTime;
                else
                    pTile->nTime = nTime - (255 - pTile->nAlpha) * 500 / 255;
            }
        }
    }
}
