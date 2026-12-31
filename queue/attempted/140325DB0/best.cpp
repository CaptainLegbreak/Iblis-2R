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
struct Room
{
    char p00[0x80];
    D2DrlgCoordsStrc coords;                // 0x80
    D2SeedStrc seed;                        // 0xA0
};
struct Game;
struct Unit;
unsigned short sub_0000000140263330(Room* r, int x, int y, unsigned int nMask);   // 0x0000000140263330
unsigned short sub_0000000140263540(Room* r, D2BoundingBoxStrc* pBox, unsigned int nMask);   // 0x0000000140263540
bool sub_00000001402EC9B0(Game* g, int level, int x, int y);   // 0x00000001402EC9B0
void* AllocUnit(int n1, int n2, int n3, int n4, void* pGame, void* p6, short n7, int n8, int n9, void* p10);   // 0x000000014032B170

inline D2SeedStrc* DUNGEON_GetSeedFromRoom(Room* r) { return r ? &r->seed : nullptr; }
inline void DUNGEON_GetRoomCoordinates(Room* r, D2DrlgCoordsStrc* c)
{
    D2_ASSERT(c);
    if (!r)
    {
        memset(c, 0, sizeof(*c));
        return;
    }
    memcpy(c, &r->coords, sizeof(*c));
}
inline unsigned short COLLISION_CheckMaskWithSizeXY(Room* r, int x, int y, const unsigned& sx, unsigned sy, unsigned short mask)
{
    if ((int)sx <= 1 && (int)sy <= 1)
        return sub_0000000140263330(r, x, y, mask);
    D2BoundingBoxStrc b(x, y, sx, sy);
    return sub_0000000140263540(r, &b, mask);
}
static inline unsigned int RollRandom(D2SeedStrc* pSeed)
{
    const unsigned long long nSeed = (unsigned long long)pSeed->nLowSeed * 0x6AC690C5 + pSeed->nHighSeed;
    pSeed->nLowSeed = (unsigned int)nSeed;
    pSeed->nHighSeed = (unsigned int)(nSeed >> 32);
    return (unsigned int)nSeed;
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
Unit* sub_0000000140325DB0(Game* g, int classId, int sx, int sy, Room* r, int side, int level, int i)
{
    D2_ASSERT(g);
    D2DrlgCoordsStrc c;
    DUNGEON_GetRoomCoordinates(r, &c);
    const int width = c.nSubtileWidth;
    const int height = c.nSubtileHeight;
    if (width < sx + 2 || height < sy + 2)
        return nullptr;
    D2SeedStrc* seed = DUNGEON_GetSeedFromRoom(r);
    int x, y;
    for (i = 0; i < 5; ++i)
    {
        switch (side)
        {
        case 1:
            x = c.nSubtileX + width / 4 + RollLimited(seed, width / 2);
            y = c.nSubtileY + RollRange(seed, 1, 2);
            break;
        case 2:
            x = c.nSubtileX + RollRange(seed, 1, 2);
            y = c.nSubtileY + height / 4 + RollLimited(seed, height / 2);
            break;
        default:
            x = RollLimited(seed, width - sx - 1) + c.nSubtileX;
            y = RollLimited(seed, height - sy - 1) + c.nSubtileY;
            break;
        }
        if (x && y && (unsigned short)x >= c.nSubtileX + 1 && (unsigned short)y >= c.nSubtileY + 1 && (unsigned short)x < c.nSubtileX + width - 1 && (unsigned short)y < c.nSubtileY + height - 1 && !COLLISION_CheckMaskWithSizeXY(r, x, y, sx + 6, sy + 6, 0x3F11) && sub_00000001402EC9B0(g, level, x, y))
            break;
    }
    if (i >= 5)
        return nullptr;
    D2_ASSERT(r);
    return (Unit*)AllocUnit(2, classId, x, y, g, r, 1, 0, 0, nullptr);
}
