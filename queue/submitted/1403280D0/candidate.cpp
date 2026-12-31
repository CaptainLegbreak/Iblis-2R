// Sets out crates or urns in a room: crates (object 46) stay what they are, any other object becomes one of the five urns by
// chance. The density and the room's size give the number of clusters; each grows from a free place in random directions, the
// longer the less likely, until eight are made.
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
__forceinline unsigned int Roll(Seed* s)
{
    const unsigned long long n = 0x6AC690C5ull * s->low + s->high;
    s->low = (unsigned int)n;
    s->high = (unsigned int)(n >> 32);
    return (unsigned int)n;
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
__forceinline unsigned int RollLimited(Seed* s, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return Roll(s) % nMax;
    return Roll(s) & (nMax - 1);
}
__forceinline unsigned int RollLimitedHighFirst(Seed* s, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return RollHighFirst(s) % nMax;
    return RollHighFirst(s) & (nMax - 1);
}
inline unsigned short COLLISION_CheckMaskWithSizeXY(D2ActiveRoomStrc* pRoom, int x, int y, int sx, int sy, unsigned short nMask)
{
    if (sx <= 1 && sy <= 1)
        return sub_0000000140263330(pRoom, x, y, nMask);
    D2BoundingBoxStrc tBox(x, y, sx, sy);
    return sub_0000000140263540(pRoom, &tBox, nMask);
}
// Whether an object of the given size can stand at a point (the body of sub_0000000140325020).
int OBJECTS_CanPlaceObject(D2ActiveRoomStrc* pRoom, D2DrlgCoordsStrc* pCoords, D2CoordStrc* pPoint, int nSizeX, int nSizeY)
{
    D2_ASSERT(pCoords);
    if (pCoords->nSubtileWidth < 2 || pCoords->nSubtileHeight < 2)
        return 0;
    if ((unsigned short)pPoint->nX <= pCoords->nSubtileX + 2 || (unsigned short)pPoint->nY <= pCoords->nSubtileY + 2 || (unsigned short)pPoint->nX >= pCoords->nSubtileX - nSizeX + pCoords->nSubtileWidth || (unsigned short)pPoint->nY >= pCoords->nSubtileY - nSizeY + pCoords->nSubtileHeight)
        return 0;
    const unsigned short nMask = COLLISION_CheckMaskWithSizeXY(pRoom, pPoint->nX, pPoint->nY, nSizeX + 2, nSizeY + 2, 0x3F11);
    if (nMask)
        return 0;
    return 1;
}

// 0x00000001403280D0
Unit* sub_00000001403280D0(Game* g, D2ActiveRoomStrc* pRoom, unsigned char nDensity, unsigned int nObjectId, unsigned short nProbability)
{
    Record* record = GetObject(g->version, nObjectId);
    D2_ASSERT(nDensity <= 128);
    Seed* pSeed = &g->objects->seed;
    if (RollLimitedFirst(pSeed, 100) > nProbability)
        return nullptr;
    int nCount = 0;
    D2DrlgCoordsStrc tCoords;
    DUNGEON_GetRoomCoordinates(pRoom, &tCoords);
    int nClusters = (((tCoords.nSubtileWidth * tCoords.nSubtileHeight) >> 7) * nDensity) >> 8;
    int nTries = 2 * nClusters;
    Unit* object = nullptr;
    for (; nClusters > 0 && nTries > 0; --nTries)
    {
        int nType = nObjectId;
        if (nObjectId != 46)
            nType = gnUrnClusterIds[Roll(pSeed) % 5];
        D2CoordStrc tBase;
        D2CoordStrc tPoint;
        tBase.nX = tCoords.nSubtileX + RollLimited(pSeed, tCoords.nSubtileWidth);
        tBase.nY = tCoords.nSubtileY + RollLimited(pSeed, tCoords.nSubtileHeight);
        tPoint.nX = tBase.nX;
        tPoint.nY = tBase.nY;
        if (OBJECTS_CanPlaceObject(pRoom, &tCoords, &tPoint, record->sizeX, record->sizeY) == 1)
        {
            if (nType != 46)
                nType = gnUrnClusterIds[Roll(pSeed) % 5];
            D2_ASSERT(pRoom);
            AllocUnit(2, nType, tBase.nX, tBase.nY, g, pRoom, 1, 0, 0, nullptr);
            int nClusterSize = 1;
            int bPlaced = 1;
            object = nullptr;
            while (!RollLimitedHighFirst(pSeed, nClusterSize >> 1) && bPlaced)
            {
                struct Attempts
                {
                    int nCount;
                } tries;
                tries.nCount = 0;
                bPlaced = 0;
                const int nLimit = 4 * nClusters;
                const int nMax = nLimit < 4 ? 4 : nLimit;
                while (!bPlaced)
                {
                    if (tries.nCount >= nMax)
                        break;
                    const int nDirection = Roll(pSeed) & 7;
                    tBase.nX += record->nXSpacing * gnObjectSpawnOffsetsX[nDirection];
                    tBase.nY += record->nYSpacing * gnObjectSpawnOffsetsY[nDirection];
                    tPoint.nX = tBase.nX;
                    tPoint.nY = tBase.nY;
                    bPlaced = OBJECTS_CanPlaceObject(pRoom, &tCoords, &tPoint, record->sizeX, record->sizeY);
                    ++tries.nCount;
                }
                if (bPlaced)
                {
                    object = (Unit*)AllocUnit(2, nType, tBase.nX, tBase.nY, g, pRoom, 1, 0, 0, nullptr);
                    if (object)
                    {
                        ++nCount;
                        if (nCount >= 8)
                            return object;
                    }
                    ++nClusterSize;
                }
            }
            --nClusters;
        }
    }
    return object;
}
