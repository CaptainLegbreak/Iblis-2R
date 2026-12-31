// Puts one trapped soul in a room: the room's own seed decides whether it comes; the room's size and the density give the
// number of tries.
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
struct Coords
{
    int x, y, w, h;                         // 0x00
    int tx, ty, tw, th;                     // 0x10
};
struct Room
{
    char p00[0x80];
    Coords coords;                          // 0x80
    Seed seed;                              // 0xA0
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
    s->low = t.low;
    s->high = t.high;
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
// 0x00000001403270C0
Unit* OBJECTS_PopulateFn9_TrappedSoul(Game* g, Room* r, unsigned char density, unsigned int id, unsigned short probability)
{
    D2_ASSERT(g);
    D2_ASSERT(density <= 128);
    Record* record = GetObject(g->version, id);
    const int sx = record->sizeX, sy = record->sizeY;
    Coords c;
    RoomCoords(r, &c);
    Seed* seed = r ? &r->seed : nullptr;
    if (RollLimited(seed, 100) > probability)
        return nullptr;
    int count = density * ((c.w * c.h) >> 7) >> 8;
    for (; count > 0; --count)
    {
        Unit* object = OBJECTS_CreateObject(g, id, sx, sy, r);
        if (object)
        {
            if (record->selectable[object->mode])
                object->flags |= 2;
            else
                object->flags &= ~2u;
            return object;
        }
    }
    return nullptr;
}
