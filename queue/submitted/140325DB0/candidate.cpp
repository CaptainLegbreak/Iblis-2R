// Looks for a free place for a shrine in a room, up to five times: along the south side, along the east side or anywhere,
// as the object row says. The place has to be free of collisions and far enough from the level's other shrines.
#include "D2Assert.h"
extern "C" void* memcpy(void*, const void*, unsigned long long);
extern "C" void* memset(void*, int, unsigned long long);

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2DrlgCoordsStrc
{
    int nSubtileX, nSubtileY, nSubtileWidth, nSubtileHeight;   // 0x00
    int nTileX, nTileY, nTileWidth, nTileHeight;               // 0x10
};
struct D2BoundingBoxStrc
{
    int nLeft, nBottom, nRight, nTop;       // 0x00
    D2BoundingBoxStrc(int x, int y, unsigned sx, unsigned sy)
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
    D2SeedStrc tSeed;                       // 0xA0
};
struct Game;
struct Unit;
unsigned short sub_0000000140263330(D2ActiveRoomStrc* r, int x, int y, int nMask);   // 0x0000000140263330
unsigned short sub_0000000140263540(D2ActiveRoomStrc* r, D2BoundingBoxStrc* pBox, unsigned int nMask);   // 0x0000000140263540
bool sub_00000001402EC9B0(Game* g, int level, int x, int y);   // 0x00000001402EC9B0
// iblis: differs the same object, seen through the types this unit names
void* AllocUnit(int n1, int n2, int n3, int n4, void* pGame, void* p6, short n7, int n8, int n9, void* p10);   // 0x000000014032B170

inline D2SeedStrc* DUNGEON_GetSeedFromRoom(D2ActiveRoomStrc* r) { return r ? &r->tSeed : nullptr; }
inline void DUNGEON_GetRoomCoordinates(D2ActiveRoomStrc* r, D2DrlgCoordsStrc* c)
{
    D2_ASSERT(c);
    if (!r)
    {
        memset(c, 0, sizeof(*c));
        return;
    }
    memcpy(c, &r->coords, sizeof(*c));
}
inline unsigned short COLLISION_CheckMaskWithSizeXY(D2ActiveRoomStrc* r, int x, int y, const unsigned& sx, unsigned sy, unsigned short mask)
{
    if ((int)sx <= 1 && (int)sy <= 1)
        return sub_0000000140263330(r, x, y, mask);
    D2BoundingBoxStrc b(x, y, sx, sy);
    return sub_0000000140263540(r, &b, mask);
}
static inline unsigned int RollRandom(D2SeedStrc* pSeed)
{
    const unsigned long long nSeed = (unsigned long long)pSeed->nLowSeed * 0x6AC690C5 + pSeed->nHighSeed;
    const unsigned int nLow = (unsigned int)nSeed;
    const unsigned int nHigh = (unsigned int)(nSeed >> 32);
    pSeed->nHighSeed = nHigh;
    pSeed->nLowSeed = nLow;
    return nLow;
}
static inline unsigned int RollLimited(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return RollRandom(pSeed) % nMax;
    return RollRandom(pSeed) & (nMax - 1);
}
static inline int RollRange(D2SeedStrc* pSeed, int nMin, int nMax)
{
    return nMin + RollLimited(pSeed, nMax - nMin);
}

// 0x0000000140325DB0
Unit* sub_0000000140325DB0(Game* g, int classId, int sx, int sy, D2ActiveRoomStrc* r, int side, int level, bool (*pfnCanPlace)(Game* g, int level, int x, int y))
{
    // non-original: the link had seen that the only caller passes this function
    if (pfnCanPlace != sub_00000001402EC9B0)
        __assume(false);
    D2_ASSERT(g);
    D2DrlgCoordsStrc c;
    DUNGEON_GetRoomCoordinates(r, &c);
    if (c.nSubtileWidth < sx + 2 || c.nSubtileHeight < sy + 2)
        return nullptr;
    D2SeedStrc* const& seed = DUNGEON_GetSeedFromRoom(r);
    int x, y, i;
    for (i = 0; i < 5; ++i)
    {
        switch (side)
        {
        case 1:
            x = c.nSubtileX + c.nSubtileWidth / 4 + RollLimited(seed, c.nSubtileWidth / 2);
            y = c.nSubtileY + RollRange(seed, 1, 2);
            break;
        case 2:
            x = c.nSubtileX + RollRange(seed, 1, 2);
            y = c.nSubtileY + c.nSubtileHeight / 4 + RollLimited(seed, c.nSubtileHeight / 2);
            break;
        default:
            x = RollLimited(seed, c.nSubtileWidth - sx - 1) + c.nSubtileX;
            y = RollLimited(seed, c.nSubtileHeight - sy - 1) + c.nSubtileY;
            break;
        }
        if (x && y && (unsigned short)x >= c.nSubtileX + 1 && (unsigned short)y >= c.nSubtileY + 1 && (unsigned short)x < c.nSubtileX + c.nSubtileWidth - 1 && (unsigned short)y < c.nSubtileY + c.nSubtileHeight - 1 && !COLLISION_CheckMaskWithSizeXY(r, x, y, sx + 6, sy + 6, 0x3F11)
            && sub_00000001402EC9B0(g, level, x, y))
            break;
    }
    if (i >= 5)
        return nullptr;
    D2_ASSERT(r);
    return (Unit*)AllocUnit(2, classId, x, y, g, r, 1, 0, 0, nullptr);
}
