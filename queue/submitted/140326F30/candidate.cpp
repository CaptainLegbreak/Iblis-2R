// Fills a room with objects of one class: the chance decides whether any come, the size of the room and the density how
// many; each gets its "can be selected" flag from the object row. Returns the last one.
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
struct Coords
{
    int x, y, w, h;                         // 0x00
    int tx, ty, tw, th;                     // 0x10
};
struct Room
{
    char p00[0x80];
    Coords coords;                          // 0x80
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
struct Unit
{
    int type, index, id;                    // 0x000
    unsigned int mode;                      // 0x00C
    char p010[0x114];
    unsigned int flags;                     // 0x124
};
struct Record
{
    char p00[0x85];
    unsigned char selectable[8];            // 0x85
    char p8D[3];
    int sizeX;                              // 0x90
    int sizeY;                              // 0x94
};
Record* GetObject(unsigned char nVersion, unsigned int nIndex);   // 0x0000000140254330
// iblis: differs the same object row under the type this unit uses
Unit* OBJECTS_CreateObject(Game* g, int classId, int sx, int sy, Room* r);   // 0x0000000140325160
void OBJECTS_SpawnFliesOnCorpse(Game* g, Unit* object);   // 0x00000001403269E0

inline void RoomCoords(Room* r, Coords* c)
{
    D2_ASSERT(c);
    if (!r)
    {
        memset(c, 0, sizeof(*c));
        return;
    }
    *c = r->coords;
}
__forceinline unsigned int RollNumber(Seed* s)
{
    SeedValue t;
    t.l = 0x6AC690C5ull * s->low + s->high;
    s->high = t.high;
    s->low = t.low;
    return s->low;
}
__forceinline unsigned int RollLimited(Seed* s, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return RollNumber(s) % static_cast<unsigned int>(nMax);
    return RollNumber(s) & (nMax - 1);
}
inline void SetFlag(Unit* p, unsigned int f, int b)
{
    if (b)
        p->flags |= f;
    else
        p->flags &= ~f;
}
inline void SetSelectable(Record* record, Unit* object)
{
    SetFlag(object, 2, record->selectable[object->mode]);
}

// 0x0000000140326F30
Unit* OBJECTS_PopulateFn3_CommonObjects(Game* g, Room* r, unsigned char density, unsigned int id, unsigned short probability)
{
    D2_ASSERT(g);
    D2_ASSERT(density <= 128);
    Record* record = GetObject(g->version, id);
    const int sx = record->sizeX, sy = record->sizeY;
    Coords c;
    RoomCoords(r, &c);
    if (RollLimited(&g->objects->seed, 100) > probability)
        return nullptr;
    int count = density * ((c.w * c.h) >> 7) >> 8;
    Unit* object;
    object = nullptr;
    for (; count > 0; --count)
    {
        if ((object = OBJECTS_CreateObject(g, id, sx, sy, r)) != nullptr)
            SetSelectable(record, object);
    }
    return object;
}
