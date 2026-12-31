#include "D2Assert.h"
extern "C" void* __cdecl memcpy(void*, const void*, unsigned long long);
#pragma intrinsic(memcpy)
struct D2UnitStrc;
struct Object_1401B5340;
struct Path
{
    unsigned short r0, x, r4, y;
    char gap8[8];
    int staticX, staticY;
    char gap18[0x88];
    int velocity;
};
struct MissileData
{
    unsigned short r0, r2, streamId, streamRange;
    char gap8[0x28];
    int targetX, targetY;
};
struct Seed
{
    unsigned low, high;
};
struct Unit_140191B90
{
    int type, cls, id, mode;
    MissileData* data;
    char gap18[0x10];
    Seed seed;
    char gap30[8];
    Path* path;
    char gap40[0xE4];
    unsigned flags;
    char gap128[4];
    int nTargetIndex;
    char gap130[0x8D];
    unsigned char version;
};
struct Record_1401B7560
{
    char prefix[0x84];
    int rangeCalc;
    char gap88[0xB8];
    short missileA, missileB;
    char gap144[0x28];
    int clientCalc;
    char gap170[0x20];
    int calc0, calc1;
    char gap198[0x20];
    int params[8];
};
Record_1401B7560* sub_0000000140067390(unsigned char, int); // 0x140067390
// iblis: differs the fields this function reads
int sub_0000000140180A70(Unit_140191B90*, int*, int*); // 0x140180A70
// iblis: differs the unit under the name this unit uses
int sub_000000014028D240(unsigned char, Object_1401B5340*, int, int, int); // 0x14028D240
// Creates a missile on the client; its last argument but one is 0 here.
inline unsigned char Version(Unit_140191B90* u)
{
    if (!u)
        return 0;
    return u->version;
}
inline int Evaluate(unsigned char v, Unit_140191B90* u, const int& calc, const int& id, const int& level)
{
    return sub_000000014028D240(v, reinterpret_cast<Object_1401B5340*>(u), calc, id, level);
}
__forceinline int X(Unit_140191B90* u)
{
    switch (u->type)
    {
    case 2:
    case 4:
    case 5:
        return u->path->staticX;
    default:
        if (u->path)
            return u->path->x;
        return 0;
    }
}
__forceinline int Y(Unit_140191B90* u)
{
    switch (u->type)
    {
    case 2:
    case 4:
    case 5:
        return u->path->staticY;
    default:
        if (u->path)
            return u->path->y;
        return 0;
    }
}
struct Tables
{
    char gap[0x1128];
    int missileCount;
};
struct Slot
{
    Tables* t;
    void* other;
};
extern Slot g_aDataTables[4]; // 0x141D259C0
// iblis: differs only the count of missileCount is read here
__forceinline int Count(unsigned char v)
{
    D2_ASSERT(v >= 1 && v <= 3);
    return g_aDataTables[v].t->missileCount;
}
struct Unit_14006C8A0;
struct Room_14006C8A0;
Room_14006C8A0* sub_000000014006C8A0(Unit_14006C8A0*); // 0x14006C8A0
int sub_00000001401B4790(Unit_140191B90*, int);                  // 0x1401B4790
// iblis: differs the same record under this unit's own type name
struct D2UnitStrc;
int sub_0000000140236A20(D2UnitStrc*);                                     // 0x140236A20
void* sub_0000000140111270(Unit_140191B90*, int, int, int, int, int, int, int, int); // 0x140111270
// iblis: differs the same record under this unit's own type name
extern const int gaMissileAroundOffsetX[8]; // 0x14162F378
extern const int gaMissileAroundOffsetY[8]; // 0x14162F398
__forceinline unsigned long long Random(Seed* s)
{
    unsigned long long nNew = s->low * 0x6AC690C5ull + s->high;
    s->high = (unsigned int)(nNew >> 32);
    s->low = (unsigned int)nNew;
    return (unsigned int)nNew;
}
__forceinline unsigned Limited(Seed* s, const int& max)
{
    if (max > 0)
    {
        if ((max - 1) & max)
            return static_cast<unsigned>(Random(s)) % static_cast<unsigned>(max);
        else
            return static_cast<unsigned>(Random(s) & static_cast<unsigned>(max - 1));
    }
    return 0;
}
inline Path* Dynamic(Unit_140191B90* u)
{
    D2_ASSERT(u);
    D2_ASSERT(u->type != 5);
    return u->path;
}
inline int CastId(Unit_140191B90* u)
{
    if (!u)
        return -1;
    return u->nTargetIndex;
}
// Fires a missile from a random place next to the unit, more or less in the way it moves.
// 0x0000000140191B90
int sub_0000000140191B90(Unit_140191B90* u, int id, int level)
{
    auto version = Version(u);
    auto row = sub_0000000140067390(version, id);
    if (!row)
        return 0;
    int missile = row->missileA;
    if (missile < 0 || missile >= Count(version))
        return 0;
    if (u)
        u->flags |= 0x40;
    if (!sub_000000014006C8A0(reinterpret_cast<Unit_14006C8A0*>(u)))
        return 0;
    auto path = Dynamic(u);
    if (!path)
        return 0;
    unsigned direction;
    if (path->velocity)
        direction = static_cast<unsigned char>(sub_0000000140236A20(reinterpret_cast<D2UnitStrc*>(u))) >> 3;
    else
        direction = Limited(&u->seed, 8);
    direction = (Limited(&u->seed, 3) + (direction + 4) % 8 - 1) & 7;
    int x = X(u) + gaMissileAroundOffsetX[direction], y = Y(u) + gaMissileAroundOffsetY[direction];
    int bonus = Evaluate(version, u, row->clientCalc, id, level);
    if (bonus > 0)
        missile += Limited(&u->seed, bonus);
    sub_0000000140111270(u, missile, x, y, id, level, CastId(u), 0, 0);
    return 1;
}
