// Non-original geometric bounding-box n2C constructor; same real four bounds, no extra operations.
#include "D2Assert.h"
extern "C" void* memcpy(void*, const void*, unsigned long long);
extern "C" void* memset(void*, int, unsigned long long);
// Complete ordinary object-init46: primaryObjects1447/CanPlace938, D2MOO898, source-anchored Init table141647EF0.
struct D2SeedStrc
{
    unsigned nLowSeed, nHighSeed;
};
#pragma pack(push, 1)
struct D2DrlgCoordsStrc
{
    int nSubtileX, nSubtileY, nSubtileWidth, nSubtileHeight;
    int tileX, tileY, tileW, tileH;
};
struct D2CoordStrc
{
    int nX, nY;
};
struct D2BoundingBoxStrc
{
    int nLeft, nBottom, nRight, nTop;
    D2BoundingBoxStrc(int x, int y, unsigned sx, unsigned sy)
    {
        nLeft = x - sx / 2;
        nRight = nLeft + sx - 1;
        nBottom = y - sy / 2;
        nTop = nBottom + sy - 1;
    }
};

#pragma pack(pop)
struct Room
{
    char gap[0x80];
    D2DrlgCoordsStrc coords;
    D2SeedStrc seed;                                               // +0xA0
};
inline D2SeedStrc* DUNGEON_GetSeedFromRoom(Room* r) { return r ? &r->seed : nullptr; }
struct Control
{
    D2SeedStrc pSeed;
};
struct Game
{
    char gap[0x21d0];
    Control* pObjectControl;
};
struct Unit
{
    int type, index, id;
    unsigned dwAnimMode;
};
struct D2ObjInitFnStrc
{
    Game* pGame;
    Unit* pObject;
    Room* pRoom;
    D2SeedStrc* pObjectregion;
    void* extra;
    int nX, nY;
};
void UNITS_ChangeAnimMode(Unit*, int);                         // 0x000000014027F320
unsigned short Collision(Room*, D2BoundingBoxStrc*, unsigned); // 0x00000001402AB2B0
// iblis: differs equivalent Room and bounding-box prefixes of canonical gameplay collision API.
struct SpawnArgs_140430680_1403708C0
{
    void* game;
    Room* room;
    void* p10;
    int id, enabled, zero, x, y, n2C;
    unsigned short flags, unknown;
    unsigned unknown2;
    void* extra = nullptr;
};
struct SpawnArgs_140430680;
void* Spawn(SpawnArgs_140430680* p0);   // 0x000000014042FF30
inline void* D2GAME_SpawnMonster(Game* g, Room* r, int x, int y, int id, int mode, int n2C, unsigned short flags)
{
    SpawnArgs_140430680_1403708C0 a;
    a.zero = 0;
    a.id = id;
    a.enabled = mode;
    a.room = r;
    a.game = g;
    a.n2C = n2C;
    a.p10 = nullptr;
    a.flags = flags;
    a.x = x;
    a.y = y;
    return Spawn((SpawnArgs_140430680*)&a);
}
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
inline Control* OBJRGN_GetObjectControlFromGame(Game* g, Room*)
{
    return g->pObjectControl;
}
unsigned short Point(Room*, int, int, unsigned); // 0x00000001402AB0A0
// iblis: differs same Room pointer prefix as matched collision point getter.
inline unsigned short COLLISION_CheckMaskWithSizeXY(Room* r, int x, int y, const unsigned& sx, unsigned sy, unsigned short mask)
{
    if ((int)sx <= 1 && (int)sy <= 1)
        return Point(r, x, y, mask);
    D2BoundingBoxStrc b(x, y, sx, sy);
    return Collision(r, &b, mask);
}
extern int gnObjectSpawnOffsetsX[8]; // 0x0000000141647E98
extern int gnObjectSpawnOffsetsY[8]; // 0x0000000141647EB8
static inline unsigned int OBJECTS_RollSeed_Inline(D2SeedStrc* pSeed)
{
    const unsigned __int64 nSeed = (unsigned __int64)pSeed->nLowSeed * 0x6AC690C5 + pSeed->nHighSeed;
    pSeed->nLowSeed = (unsigned int)nSeed;
    pSeed->nHighSeed = (unsigned int)(nSeed >> 32);
    return (unsigned int)nSeed;
}

static inline unsigned int OBJECTS_RollLimited_Inline(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
    {
        return 0;
    }
    if ((nMax - 1) & nMax)
    {
        return OBJECTS_RollSeed_Inline(pSeed) % nMax;
    }
    return OBJECTS_RollSeed_Inline(pSeed) & (nMax - 1);
}

static inline unsigned int OBJECTS_RollSeedHi_Inline(D2SeedStrc* pSeed)
{
    const unsigned __int64 nSeed = (unsigned __int64)pSeed->nHighSeed + (unsigned __int64)pSeed->nLowSeed * 0x6AC690C5;
    pSeed->nHighSeed = (unsigned int)(nSeed >> 32);
    pSeed->nLowSeed = (unsigned int)nSeed;
    return (unsigned int)nSeed;
}

static int __stdcall OBJECTS_CanPlaceObjectWithClearance(Room* pRoom, int nSizeY, D2DrlgCoordsStrc* pDrlgCoords, D2CoordStrc* pCoord, int nSizeX)
{
    if (pDrlgCoords->nSubtileWidth < nSizeX + 2 || pDrlgCoords->nSubtileHeight < nSizeY + 2)
    {
        return 0;
    }

    if ((unsigned short)pCoord->nX > pDrlgCoords->nSubtileX + 1 && (unsigned short)pCoord->nY > pDrlgCoords->nSubtileY + 1 && (unsigned short)pCoord->nX < pDrlgCoords->nSubtileX - nSizeX + pDrlgCoords->nSubtileWidth - 2 && (unsigned short)pCoord->nY < pDrlgCoords->nSubtileY - nSizeY + pDrlgCoords->nSubtileHeight - 2 && !COLLISION_CheckMaskWithSizeXY(pRoom, pCoord->nX, pCoord->nY, nSizeX + 7, nSizeY + 7, 0xC01) && !COLLISION_CheckMaskWithSizeXY(pRoom, pCoord->nX, pCoord->nY, nSizeX, nSizeY, 0x3F11))
    {
        return 1;
    }
    return 0;
}

struct Game_140336E40;
bool sub_0000000140336E40(Game_140336E40* pGame, int nList, int nX, int nY);   // 0x0000000140336E40
void* AllocUnit(int n1, int n2, int n3, int n4, void* pGame, void* p6, short n7, int n8, int n9, void* p10);   // 0x00000001403767C0
// Real ordinary modern10-slot allocation, confirmed freshly exact Flies371E30; all slots retained.
// 0x00000001403708C0
Unit* OBJECTS_CreateObjectAway(Game* g, int classId, int sx, int sy, Room* r, int list)
{
    D2_ASSERT(g);
    D2DrlgCoordsStrc c;
    DUNGEON_GetRoomCoordinates(r, &c);
    const int width = c.nSubtileWidth;
    const int height = c.nSubtileHeight;
    if (width < 2 || height < 2 || width <= sx || height <= sy)
        return nullptr;
    D2SeedStrc* seed = DUNGEON_GetSeedFromRoom(r);
    int x, y, i;
    for (i = 0; i < 5; ++i)
    {
        x = OBJECTS_RollLimited_Inline(seed, width - sx - 1) + c.nSubtileX;
        y = OBJECTS_RollLimited_Inline(seed, height - sy - 1) + c.nSubtileY;
        if (x && y && (unsigned short)x >= c.nSubtileX + 1 && (unsigned short)y >= c.nSubtileY + 1 && (unsigned short)x < c.nSubtileX + width - 1 && (unsigned short)y < c.nSubtileY + height - 1 && !COLLISION_CheckMaskWithSizeXY(r, x, y, sx + 6, sy + 6, 0x3F11) && sub_0000000140336E40((Game_140336E40*)g, list, x, y))
            break;
    }
    if (i >= 5)
        return nullptr;
    D2_ASSERT(r);
    return ((Unit*)AllocUnit(2, classId, x, y, (void*)g, (void*)r, 1, 0, 0, nullptr));
}
