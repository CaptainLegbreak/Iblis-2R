// Puts a small group of stolen-guard corpses in a room: the chance decides whether any come, then one of four shapes is
// picked and up to eight places are tried for its middle; every free spot of the shape gets a corpse with flies.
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
};
Record* GetObject(unsigned char nVersion, unsigned int nIndex);   // 0x0000000140254330
// iblis: differs the same object, seen through the types this unit names
void* AllocUnit(int nUnitType, int nClassId, int nX, int nY, void* pGame, void* pRoom, short nMode, int nArg8, int nArg9, void* pArg10);   // 0x000000014032B170
unsigned short sub_0000000140263540(D2ActiveRoomStrc* pRoom, D2BoundingBoxStrc* pBox, unsigned int nMask);   // 0x0000000140263540
unsigned short sub_0000000140263330(D2ActiveRoomStrc* pRoom, int nX, int nY, int nMask);   // 0x0000000140263330
// non-original: the link had seen that it keeps none of the addresses it gets.
__declspec(noalias) int sub_0000000140324E80(D2ActiveRoomStrc* pRoom, D2DrlgCoordsStrc* pCoords, D2CoordStrc* pPoint, int nSizeX, int nSizeY);   // 0x0000000140324E80
// iblis: differs the same object, seen through the types this unit names
void OBJECTS_SpawnFliesOnCorpse(Game* g, Unit* object);   // 0x00000001403269E0
struct Cluster
{
    D2CoordStrc* pOffsets;                  // 0x00
    int nCount;                             // 0x08
};
extern Cluster gaClusters[4];               // 0x0000000141901800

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
__forceinline unsigned int RollHi(Seed* s)
{
    SeedValue t;
    t.l = 0x6AC690C5ull * s->low + s->high;
    s->high = t.high;
    s->low = t.low;
    return s->low;
}
__forceinline unsigned int RollLo(Seed* s)
{
    const unsigned long long n = (unsigned long long)s->low * 0x6AC690C5 + s->high;
    s->low = (unsigned int)n;
    s->high = (unsigned int)(n >> 32);
    return (unsigned int)n;

}
__forceinline unsigned int RollThird(Seed* s)
{
    const unsigned long long n = (unsigned long long)s->low * 0x6AC690C5 + s->high;
    s->low = (unsigned int)n;
    s->high = (unsigned int)(n >> 32);
    return (unsigned int)n;
 }
__forceinline unsigned int RollLimitedThird(Seed* s, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return RollThird(s) % static_cast<unsigned int>(nMax);
    return RollThird(s) & (nMax - 1);
}
__forceinline unsigned int RollLimitedHi(Seed* s, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return RollHi(s) % static_cast<unsigned int>(nMax);
    return RollHi(s) & (nMax - 1);
}
__forceinline unsigned int RollLimited(Seed* s, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return RollLo(s) % nMax;
    return RollLo(s) & (nMax - 1);

}
inline unsigned short COLLISION_CheckMaskWithSizeXY(D2ActiveRoomStrc* pRoom, int x, int y, const unsigned int& sx, unsigned int sy, unsigned short nMask)
{
    if ((int)sx <= 1 && (int)sy <= 1)
        return sub_0000000140263330(pRoom, x, y, nMask);
    D2BoundingBoxStrc tBox(x, y, sx, sy);
    return sub_0000000140263540(pRoom, &tBox, nMask);
}
__forceinline int CanPlace(D2ActiveRoomStrc* pRoom, D2DrlgCoordsStrc* pCoords, D2CoordStrc* pPoint, int nSizeX, int nSizeY)
{
    D2_ASSERT(pCoords);
    if (pCoords->nSubtileWidth < nSizeX + 2 || pCoords->nSubtileHeight < nSizeY + 2)
        return 0;
    if ((unsigned short)pPoint->nX <= pCoords->nSubtileX + 1 || (unsigned short)pPoint->nY <= pCoords->nSubtileY + 1)
        return 0;
    if ((unsigned short)pPoint->nX >= pCoords->nSubtileWidth - 2 + (pCoords->nSubtileX - nSizeX) || (unsigned short)pPoint->nY >= pCoords->nSubtileHeight - 2 + (pCoords->nSubtileY - nSizeY))
        return 0;
    if (COLLISION_CheckMaskWithSizeXY(pRoom, pPoint->nX, pPoint->nY, nSizeX + 7, nSizeY + 7, 0xC01))
        return 0;
    if (COLLISION_CheckMaskWithSizeXY(pRoom, pPoint->nX, pPoint->nY, nSizeX, nSizeY, 0x3F11))
        return 0;
    return 1;

}
__forceinline int CanPlace(D2ActiveRoomStrc* pRoom, D2DrlgCoordsStrc* pCoords, int nX, int nY, int nSizeX, int nSizeY)
{
    D2_ASSERT(pCoords);
    if (pCoords->nSubtileWidth < nSizeX + 2 || pCoords->nSubtileHeight < nSizeY + 2)
        return 0;
    if ((unsigned short)nX <= pCoords->nSubtileX + 1 || (unsigned short)nY <= pCoords->nSubtileY + 1)
        return 0;
    if ((unsigned short)nX >= pCoords->nSubtileX - nSizeX + pCoords->nSubtileWidth - 2 || (unsigned short)nY >= pCoords->nSubtileY - nSizeY + pCoords->nSubtileHeight - 2)
        return 0;
    if (COLLISION_CheckMaskWithSizeXY(pRoom, nX, nY, nSizeX + 7, nSizeY + 7, 0xC01))
        return 0;
    if (COLLISION_CheckMaskWithSizeXY(pRoom, nX, nY, nSizeX, nSizeY, 0x3F11))
        return 0;
    return 1;

}

// 0x0000000140326B00
Unit* sub_0000000140326B00(Game* g, D2ActiveRoomStrc* pRoom, unsigned char nDensity, unsigned int nClassId, unsigned short nProbability)
{
    D2_ASSERT(g);
    Seed* pSeed = &g->objects->seed;
    if (RollLimitedHi(pSeed, 100) > nProbability)
        return nullptr;
    const int nCluster = RollLimitedHi(pSeed, 4);
    Record* record = GetObject(g->version, nClassId);
    const int nSizeX = record->sizeX;
    const int nSizeY = record->sizeY;
    D2DrlgCoordsStrc tCoords;
    DUNGEON_GetRoomCoordinates(pRoom, &tCoords);
    Unit* object = nullptr;
    int nTries = 8;
    D2CoordStrc tBase;
    while (true)
    {
        tBase.nX = tCoords.nSubtileX + RollLimited(pSeed, tCoords.nSubtileWidth - nSizeX - 1);
        tBase.nY = tCoords.nSubtileY + RollLimited(pSeed, tCoords.nSubtileHeight - nSizeY - 1);
        if (CanPlace(pRoom, &tCoords, tBase.nX, tBase.nY, 5, 5) == 1)
            break;
        --nTries;
        if (nTries <= 0)
            return nullptr;
    }
    for (int i = 0; i < gaClusters[nCluster].nCount; ++i)
    {
        D2CoordStrc tPoint;
        tPoint.nX = gaClusters[nCluster].pOffsets[i].nX + tBase.nX;
        tPoint.nY = gaClusters[nCluster].pOffsets[i].nY + tBase.nY;
        if (sub_0000000140324E80(pRoom, &tCoords, &tPoint, nSizeX, nSizeY) == 1)
        {
            const unsigned int nCorpseId = (RollThird(pSeed) & 1) + 0x39;
            D2_ASSERT(nCorpseId <= 0x3A);
            D2_ASSERT(pRoom);
            object = (Unit*)AllocUnit(2, nCorpseId, tPoint.nX, tPoint.nY, g, pRoom, 1, 0, 0, nullptr);
            if (object)
                OBJECTS_SpawnFliesOnCorpse(g, object);
        }
    }
    return object;
}
