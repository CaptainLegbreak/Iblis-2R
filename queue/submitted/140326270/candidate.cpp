// Sets out caskets, urns, mummy coffins or baskets in a room, by the object asked for: one of its kinds at a free place, then more
// around it in random directions, the longer the less likely. Urns and baskets stand close together, the others further apart.
#include "D2Assert.h"
extern "C" void* memset(void*, int, unsigned long long);

struct Seed
{
    unsigned int low;                       // 0x00
    unsigned int high;                      // 0x04
};
union SeedValue
{
    unsigned long long l;
    struct
    {
        unsigned int low;
        unsigned int high;
    };
};
struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};
struct D2DrlgCoordsStrc
{
    int nSubtileX;                          // 0x00
    int nSubtileY;                          // 0x04
    int nSubtileWidth;                      // 0x08
    int nSubtileHeight;                     // 0x0C
    int nTileX, nTileY, nTileWidth, nTileHeight;
    D2DrlgCoordsStrc() {}
};
struct D2BoundingBoxStrc
{
    int nLeft;                              // 0x00
    int nBottom;                            // 0x04
    int nRight;                             // 0x08
    int nTop;                               // 0x0C
    D2BoundingBoxStrc(int x, int y, unsigned int sx, unsigned int sy)
    {
        nLeft = x - sx / 2;
        nRight = nLeft + sx - 1;
        nBottom = y - sy / 2;
        nTop = nBottom + sy - 1;
    }
};
struct D2ActiveRoomStrc
{
    char p00[0x80];
    D2DrlgCoordsStrc coords;                // 0x80
};
struct Control
{
    Seed seed;                              // 0x00
};
struct Game
{
    char p000[0x106];
    unsigned char version;                  // 0x106
    char p107[0x20C9];
    Control* objects;                       // 0x21D0
};
struct Unit;
struct Record
{
    char p00[0x90];
    int sizeX;                              // 0x90
    int sizeY;                              // 0x94
    char p98[0x8A];
    unsigned char nXSpacing;                // 0x122
    unsigned char nYSpacing;                // 0x123
};
Record* GetObject(unsigned char nVersion, unsigned int nIndex);   // 0x0000000140254330
// iblis: differs the same object, seen through the types this unit names
void* AllocUnit(int nUnitType, int nClassId, int nX, int nY, void* pGame, void* pRoom, short nMode, int nArg8, int nArg9, void* pArg10);   // 0x000000014032B170
unsigned short sub_0000000140263540(D2ActiveRoomStrc* pRoom, D2BoundingBoxStrc* pBox, unsigned int nMask);   // 0x0000000140263540
unsigned short sub_0000000140263330(D2ActiveRoomStrc* pRoom, int nX, int nY, int nMask);   // 0x0000000140263330
extern int gnUrnClusterIds[5];              // 0x00000001418FF9F8
extern int gnCasket6ClusterIds[2];          // 0x0000000141901868
extern int gnCasketClusterIds[3];           // 0x00000001419017F0
extern int gnMummyCoffinClusterIds[2];      // 0x00000001418FFA58
extern int gnBasketClusterIds[2];           // 0x00000001419018F0
// non-original: the link had seen that it keeps none of the addresses it gets.
__declspec(noalias) int sub_0000000140324E80(D2ActiveRoomStrc* pRoom, D2DrlgCoordsStrc* pCoords, D2CoordStrc* pPoint, int nSizeX, int nSizeY);   // 0x0000000140324E80
// iblis: differs the same object, seen through the types this unit names
extern int gnObjectSpawnOffsetsX[8];        // 0x0000000141572030
extern int gnObjectSpawnOffsetsY[8];        // 0x0000000141572050

inline void DUNGEON_GetRoomCoordinates(D2ActiveRoomStrc* pRoom, D2DrlgCoordsStrc* pCoords)
{
    D2_ASSERT(pCoords);
    if (!pRoom)
    {
        memset(pCoords, 0, sizeof(*pCoords));
        return;
    }
    *pCoords = pRoom->coords;
}
// The game's random numbers. The same roll is written out with the two halves stored in either order.
__forceinline unsigned int RollFirst(Seed* s)
{
    SeedValue t;
    t.l = 0x6AC690C5ull * s->low + s->high;
    const unsigned int n = t.low;
    s->low = n;
    s->high = t.high;
    return n;
}
__forceinline unsigned int RollHighFirst(Seed* s)
{
    const unsigned long long n = 0x6AC690C5ull * s->low + s->high;
    const unsigned int nLow = (unsigned int)n;
    const unsigned int nHigh = (unsigned int)(n >> 32);
    s->high = nHigh;
    s->low = nLow;
    return nLow;
}
__forceinline unsigned int RollLimitedFirst(Seed* s, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return RollFirst(s) % nMax;
    return RollFirst(s) & (nMax - 1);
}
__forceinline unsigned int RollLimitedHighFirst(Seed* s, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return RollHighFirst(s) % nMax;
    return RollHighFirst(s) & (nMax - 1);
}
__forceinline unsigned int Roll(Seed* s)
{
    const unsigned long long n = 0x6AC690C5ull * s->low + s->high;
    const unsigned int nLow = (unsigned int)n;
    const unsigned int nHigh = (unsigned int)(n >> 32);
    s->low = nLow;
    s->high = nHigh;
    return nLow;
}
__forceinline unsigned int RollLimited(Seed* s, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return Roll(s) % nMax;
    return Roll(s) & (nMax - 1);
}
inline unsigned short COLLISION_CheckMaskWithSizeXY(D2ActiveRoomStrc* pRoom, int x, int y, int sx, int sy, unsigned short nMask)
{
    if (sx <= 1 && sy <= 1)
        return sub_0000000140263330(pRoom, x, y, nMask);
    D2BoundingBoxStrc tBox(x, y, sx, sy);
    return sub_0000000140263540(pRoom, &tBox, nMask);
}

// Whether an object of the given size can stand at a point (the body of sub_0000000140325020). It gets the room's place and size
// one by one here, because the link had seen that nothing changes them and the game keeps them in registers.
__forceinline int OBJECTS_CanPlaceObject(D2ActiveRoomStrc* pRoom, int nLeft, int nBottom, int nWidth, int nHeight, D2CoordStrc* pPoint, int nSizeX, int nSizeY)
{
    if (nWidth < 2 || nHeight < 2)
        return 0;
    if ((unsigned short)pPoint->nX > nLeft + 2 && (unsigned short)pPoint->nY > nBottom + 2 && (unsigned short)pPoint->nX < nLeft - nSizeX + nWidth && (unsigned short)pPoint->nY < nBottom - nSizeY + nHeight)
    {
        if (!COLLISION_CheckMaskWithSizeXY(pRoom, pPoint->nX, pPoint->nY, nSizeX + 2, nSizeY + 2, 0x3F11))
            return 1;
    }
    return 0;
}
// The same limited roll, with one less than the limit worked out by the caller.
__forceinline unsigned int RollLimitedByMask(Seed* s, int nMax, int nMask)
{
    const int& nBits = nMask & nMax;
    if (nMax <= 0)
        return 0;
    if (nBits)
        return Roll(s) % nMax;
    return Roll(s) & (nMax - 1);
}
// 0x0000000140326270
Unit* sub_0000000140326270(Game* g, D2ActiveRoomStrc* pRoom, unsigned char nDensity, unsigned int nObjectId, unsigned short nProbability)
{
    Record* record = GetObject(g->version, nObjectId);
    const int nSizeX = record->sizeX;
    const int nSizeY = record->sizeY;
    D2DrlgCoordsStrc tCoords;
    DUNGEON_GetRoomCoordinates(pRoom, &tCoords);
    Seed* pSeed = &g->objects->seed;
    if (RollLimitedFirst(pSeed, 100) > nProbability)
        return nullptr;
    bool bSmall = false;
    int nTries = 12;
    int* pIds;
    int nRange;
    int nBase;
    if (nObjectId == 3)
    {
        nObjectId = 2;
        pIds = gnCasket6ClusterIds;
        nRange = 5;
        nTries = 18;
        nBase = 5;
    }
    else if (nObjectId == 79 || nObjectId == 1)
    {
        pIds = gnCasketClusterIds;
        nObjectId = 3;
        nRange = 5;
        nBase = 5;
    }
    else if (nObjectId == 4)
    {
        nObjectId = 5;
        nBase = 1;
        pIds = gnUrnClusterIds;
        bSmall = true;
        nRange = 0;
    }
    else if (nObjectId == 89)
    {
        pIds = gnMummyCoffinClusterIds;
        nObjectId = 2;
        nRange = 5;
        nBase = 5;
    }
    else if (nObjectId == 208 || nObjectId == 209)
    {
        pIds = gnBasketClusterIds;
        nBase = 1;
        nObjectId = 2;
        bSmall = true;
        nRange = 0;
    }
    else
    {
        return nullptr;
    }
    const int nHeight = tCoords.nSubtileHeight;
    const int nWidth = tCoords.nSubtileWidth;
    int nClusters = (((nWidth * nHeight) >> 7) * nDensity) >> 8;
    Unit* object = nullptr;
    if (nClusters > 0)
    {
        const int nBottom = tCoords.nSubtileY;
        const int nLeft = tCoords.nSubtileX;
        while (nClusters > 0 && nTries > 0)
        {
            const int nType = pIds[RollLimitedHighFirst(pSeed, nObjectId)];
            D2CoordStrc tBase;
            tBase.nX = nLeft + RollLimited(pSeed, nWidth - nSizeX - 1);
            tBase.nY = nBottom + RollLimited(pSeed, nHeight - nSizeY - 1);
            D2CoordStrc tPoint;
            tPoint.nX = tBase.nX;
            tPoint.nY = tBase.nY;
            if (sub_0000000140324E80(pRoom, &tCoords, &tPoint, record->sizeX, record->sizeY) == 1)
            {
                D2_ASSERT(pRoom);
                AllocUnit(2, nType, tBase.nX, tBase.nY, g, pRoom, 1, 0, 0, nullptr);
                int nClusterSize = 1;
                int bPlaced = 1;
                object = nullptr;
                while (!RollLimitedHighFirst(pSeed, nClusterSize >> 1) && bPlaced)
                {
                    int i = 0;
                    bPlaced = 0;
                    const int nMax = 3 * (nClusters < 4 ? 4 : nClusters);
                    while (!bPlaced)
                    {
                        if (i >= nMax)
                            break;
                        const unsigned int nDirection = RollHighFirst(pSeed) & 7;
                        tBase.nX += 2 * gnObjectSpawnOffsetsX[nDirection] * (nBase + RollLimited(pSeed, nRange));
                        tBase.nY += 2 * gnObjectSpawnOffsetsY[nDirection] * (nBase + RollLimitedByMask(pSeed, nRange, nRange - 1));
                        tPoint.nX = tBase.nX;
                        tPoint.nY = tBase.nY;
                        if (bSmall)
                            bPlaced = OBJECTS_CanPlaceObject(pRoom, nLeft, nBottom, nWidth, nHeight, &tPoint, record->sizeX, record->sizeY);
                        else
                            bPlaced = sub_0000000140324E80(pRoom, &tCoords, &tPoint, record->sizeX, record->sizeY);
                        ++i;
                    }
                    if (bPlaced)
                    {
                        object = (Unit*)AllocUnit(2, pIds[RollLimitedHighFirst(pSeed, nObjectId)], tBase.nX, tBase.nY, g, pRoom, 1, 0, 0, nullptr);
                        ++nClusterSize;
                    }
                }
                --nClusters;
            }
            --nTries;
        }
    }
    return object;
}
