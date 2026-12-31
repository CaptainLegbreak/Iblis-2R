// Puts one shrine in a room: a level that is three quarters full without a healing shrine always tries (30 times),
// otherwise the chance decides (3 tries). A forced one becomes a healing shrine; the place is kept for the level.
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
    Seed s;
};
struct Coord
{
    int x;                                  // 0x00
    int y;                                  // 0x04
};
struct Region
{
    char p00[4];
    int processed;                          // 0x04
    int populated;                          // 0x08
    char p0C[4];
    int healing;                            // 0x10
    int shrines;                            // 0x14
    int count;                              // 0x18
    char p1C[4];
    Coord wells[4];                         // 0x20
    Coord coords[10];                       // 0x40
};
struct Control
{
    Seed seed;                              // 0x00
    int counts[8];                          // 0x08
    int* ids[8];                            // 0x28
    Region* regions[1024];                  // 0x68
};
struct Game
{
    char p000[0x106];
    unsigned char version;                  // 0x106
    char p107[0x20C9];
    Control* objects;                       // 0x21D0
};
struct Level
{
    char p000[0x1F8];
    int id;                                 // 0x1F8
};
struct RoomEx
{
    char p00[0x50];
    unsigned int flags;                     // 0x50
    char p54[0x3C];
    Level* level;                           // 0x90
};
struct Coords
{
    int x, y, w, h;                         // 0x00
    int tx, ty, tw, th;                     // 0x10
};
struct Room
{
    char p00[0x18];
    RoomEx* data;                           // 0x18
    char p20[0x60];
    Coords coords;                          // 0x80
    Seed seed;                              // 0xA0
};
struct Path
{
    char p00[2];
    unsigned short x;                       // 0x02
    char p04[2];
    unsigned short y;                       // 0x06
};
struct StaticPath
{
    char p00[0x10];
    int x;                                  // 0x10
    int y;                                  // 0x14
};
struct ShrineRecord
{
    char p00[0x1C];
};
struct ObjectData
{
    char p00[8];
    unsigned char interactType;             // 0x08
    char p09[7];
    ShrineRecord* shrine;                   // 0x10
};
struct Unit
{
    int type, index, id;                    // 0x000
    unsigned int mode;                      // 0x00C
    ObjectData* data;                       // 0x010
    char p018[0x20];
    union
    {
        Path* path;                         // 0x038
        StaticPath* stat;
    };
    char p040[0xE4];
    unsigned int flags;                     // 0x124
    char p128[0x95];
    unsigned char version;                  // 0x1BD
};
struct Record
{
    char p00[0x85];
    unsigned char selectable[8];            // 0x85
    char p8D[3];
    int sizeX;                              // 0x90
    int sizeY;                              // 0x94
    char p98[0x64];
    unsigned char side;                     // 0xFC
    char pFD[0x3B];
    int subclass;                           // 0x138
};
Record* GetObject(unsigned char nVersion, unsigned int nIndex);   // 0x0000000140254330
// iblis: differs the same object row under the type this unit uses
Unit* sub_0000000140325DB0(Game* g, int classId, int sx, int sy, Room* r, int side, int level, bool (*pfnCanPlace)(Game* g, int level, int x, int y));   // 0x0000000140325DB0
bool sub_00000001402EC9B0(Game* g, int level, int x, int y);   // 0x00000001402EC9B0
// iblis: differs the game under the type this unit uses
unsigned char sub_0000000140236B10(Unit* object);   // 0x0000000140236B10
int sub_0000000140323560(Game* g, unsigned char type, unsigned int nArg3);   // 0x0000000140323560
struct D2DataTablesStrc
{
    char p000[0x19B0];
    ShrineRecord* pShrinesTxt;              // 0x19B0
    unsigned long long nShrinesTxtRecordCount; // 0x19B8
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pTables;              // 0x00
    void* p08;                              // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
__forceinline unsigned int RollNumber(Seed* s)
{
    SeedValue t;
    t.l = 0x6AC690C5ull * s->low + s->high;
    const unsigned int n = t.low;
    s->low = n;
    s->high = t.high;
    return n;
}
__forceinline unsigned int RollLimited(Seed* s, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return RollNumber(s) % static_cast<unsigned int>(nMax);
    return RollNumber(s) & (nMax - 1);
}

inline int ExLevelId2(RoomEx* ex)
{
    D2_ASSERT(ex);
    if (ex->flags & 0x800000)
        return 0;
    return ex->level->id;
}
inline int LevelId(Room* r)
{
    if (r)
        return ExLevelId2(r->data);
    return 0;
}
__forceinline int GetX(Unit* u)
{
    switch (u->type)
    {
    case 2:
    case 4:
    case 5:
        return u->stat->x;
    default:
        if (u->path)
            return u->path->x;
        return 0;
    }
}
__forceinline int GetY(Unit* u)
{
    switch (u->type)
    {
    case 2:
    case 4:
    case 5:
        return u->stat->y;
    default:
        if (u->path)
            return u->path->y;
        return 0;
    }
}
inline void SetSelectable(Unit* u, int b)
{
    if (!u)
        return;
    if (b)
        u->flags |= 2;
    else
        u->flags &= ~2u;
}
inline Region* GetRegion(Game* g, int level)
{
    return g->objects->regions[level];
}
inline D2DataTablesStrc* GetTables(unsigned char v)
{
    D2_ASSERT(v >= 1 && v <= 3);
    return g_aDataTables[v].pTables;
}
inline ShrineRecord* GetShrineRecord(unsigned char v, int id)
{
    D2DataTablesStrc* t = GetTables(v);
    const unsigned long long n = (unsigned int)id;
    D2_ASSERT(n < t->nShrinesTxtRecordCount);
    return &t->pShrinesTxt[n];
}
inline void SetInteractType(Unit* u, unsigned char type)
{
    D2_ASSERT(u);
    D2_ASSERT(u->type == 2);
    u->data->interactType = type;
}
inline void SetShrineRecord(Unit* u, ShrineRecord* shrine)
{
    D2_ASSERT(u);
    if (u->type == 2)
        u->data->shrine = shrine;
    else
        D2_ASSERT(false);
}
inline void SetSubclass(Unit* u)
{
    Record* record = GetObject(u->version, u->index);
    unsigned int n = 84;
    if (record->subclass && record->subclass < 573)
        n = record->subclass;
    u->index = n;
}
inline bool MustSpawnShrine(Game* g, int level)
{
    Region* r = GetRegion(g, level);
    if (r->populated > 0 && (r->processed << 7) / r->populated > 96 && !r->healing)
        return true;
    return false;
}
inline bool CannotSpawnShrine(Game* g, int level)
{
    Region* r = GetRegion(g, level);
    if (r->shrines == 10)
        return true;
    if (r->shrines > r->populated / 8)
        return true;
    return false;
}
inline void AddHealing(Game* g, int level)
{
    Region* r = GetRegion(g, level);
    ++r->healing;
}
inline void AddShrine(Game* g, int level, int x, int y)
{
    Region* r = GetRegion(g, level);
    if (r->shrines >= 10)
        return;
    r->coords[r->shrines].x = x;
    r->coords[r->shrines].y = y;
    ++r->shrines;
}

// 0x0000000140327690
Unit* OBJECTS_PopulateFn2_WaypointShrine(Game* g, Room* r, unsigned char density, unsigned int id, unsigned short probability)
{
    D2_ASSERT(g);
    Record* record = GetObject(g->version, id);
    const int sx = record->sizeX, sy = record->sizeY;
    const int level = LevelId(r);
    Seed* seed = r ? &r->seed : nullptr;
    const unsigned int roll = RollLimited(seed, 100);
    int tries = 3;
    bool force = false;
    if (MustSpawnShrine(g, level))
    {
        force = true;
        tries = 30;
    }
    else if (roll > probability)
        return nullptr;
    if (CannotSpawnShrine(g, level))
        return nullptr;
    for (; tries > 0; --tries)
    {
        Unit* object = sub_0000000140325DB0(g, id, sx, sy, r, record->side, level, sub_00000001402EC9B0);
        if (object)
        {
            SetSelectable(object, record->selectable[object->mode]);
            if (sub_0000000140236B10(object) != 2)
            {
                if (force)
                {
                    SetSubclass(object);
                    sub_0000000140323560(g, 2, 1);
                    SetInteractType(object, 2);
                    SetShrineRecord(object, GetShrineRecord(g->version, 2));
                    AddHealing(g, level);
                }
            }
            else
                AddHealing(g, level);
            AddShrine(g, level, GetX(object), GetY(object));
            return object;
        }
    }
    return nullptr;
}
