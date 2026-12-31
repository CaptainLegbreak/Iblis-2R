#include "D2Assert.h"
extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct Level
{
    char gap[0x1F8];
    int id;
};
struct RoomEx
{
    char gap[0x90];
    Level* level;
};
struct D2ActiveRoomStrc
{
    char gap[0x18];
    RoomEx* data;
};
struct Path
{
    unsigned short fx, x, fy, y;
    char gap8[8];
    int staticX, staticY;
    char gap18[8];
    D2ActiveRoomStrc* pRoom;
};
struct Data
{
    char gap[0xC];
    short skill, level;
};
struct Seed
{
    unsigned low, high;
};
struct D2UnitStrc
{
    int type;
    char gap4[0xC];
    Data* data;
    char gap18[0x10];
    Seed seed;
    char gap30[8];
    Path* path;
    char gap40[0xEC];
    int dwOwnerGUID;
};
struct D2MissileStrc
{
    unsigned dwFlags;
    D2UnitStrc *owner, *origin, *target;
    int missile, x, y, targetX, targetY, gfx, velocity, skill, level, loops;
    char gap48[0x14];
    int nRange;
    char gap60[8];
    int castId;
    char gap6C[4];
    int initializer, initArg;
    char gap78[0x20];
};
static_assert(sizeof(D2MissileStrc) == 152, "descriptor");
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x140237CA0
struct Unit;
struct Unit_140067500;
Unit* sub_0000000140067500(Unit_140067500*);                         // 0x140067500
void* MISSILE_CreateClientMissile(D2MissileStrc*, int);                     // 0x140110210
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc*, int, int); // 0x140255D60
struct Point
{
    int x, y;
};
struct Object_140A36AA0;
struct Object_140A36AA0_1;
struct Object_140A36AA0_2;
int sub_0000000140265650(Object_140A36AA0_2*, Object_140A36AA0*, Object_140A36AA0_1*, int); // 0x140265650
inline D2ActiveRoomStrc* Room(D2UnitStrc* u)
{
    D2_ASSERT(u);
    switch (u->type)
    {
    case 2:
    case 4:
    case 5:
        return reinterpret_cast<D2ActiveRoomStrc**>(u->path)[0];
    default:
        if (u->path)
            return u->path->pRoom;
        return nullptr;
    }
}
inline int X(D2UnitStrc* u)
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
inline int Y(D2UnitStrc* u)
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
inline int Type(D2UnitStrc* u)
{
    if (!u)
        return 6;
    return u->type;
}
inline int Skill(D2UnitStrc* u)
{
    if (u && Type(u) == 3)
    {
        auto data = u->data;
        if (!data)
            return 0;
        return data->skill;
    }
    return 0;
}
inline int SkillLevel(D2UnitStrc* u)
{
    if (u && Type(u) == 3)
    {
        auto data = u->data;
        if (!data)
            return 0;
        return data->level;
    }
    return 0;
}
inline int Context(D2UnitStrc* u)
{
    if (u)
        return u->dwOwnerGUID;
    return -1;
}
__forceinline unsigned Random(Seed* s)
{
    unsigned long long nNew = s->low * 0x6AC690C5ull + s->high;
    s->high = *(unsigned int*)((char*)&nNew + 4);
    s->low = *(unsigned int*)&nNew;
    return s->low;
}
inline int Limited(Seed* s, const int& n)
{
    if (n <= 0)
        return 0;
    if ((unsigned int)(n - 1) & (unsigned int)n)
        return (unsigned int)Random(s) % (unsigned int)n;
    return (unsigned int)Random(s) & (n - 1);
}
inline bool Town(D2ActiveRoomStrc* r)
{
    int id = r->data->level->id;
    switch (id)
    {
    case 1:
    case 40:
    case 75:
    case 103:
    case 109:
        return true;
    default:
        return false;
    }
}
inline bool Visible(int distance, int x, int y, D2ActiveRoomStrc* r, int dx, int dy)
{
    if (!r)
        return false;
    if (dx * dx + dy * dy > distance)
        return false;
    Point begin{x, y}, end{x + dx, y + dy};
    return !sub_0000000140265650(reinterpret_cast<Object_140A36AA0_2*>(r), reinterpret_cast<Object_140A36AA0*>(&begin),
                                 reinterpret_cast<Object_140A36AA0_1*>(&end), 4);
}
// Throws missiles of the listed kinds over the open ground within range of the unit, each spot with the given
// chance.
// 0x1400F5EF0
void sub_00000001400F5EF0(D2UnitStrc* u, const int* missiles, int count, int range, int offset, int chance)
{
    if (!UNITS_GetRoom(u))
        return;
    D2_ASSERT(u);
    auto address = reinterpret_cast<unsigned long long>(u) + 0x28;
    if (!address)
        return;
    auto seed = &u->seed;
    D2MissileStrc p;
    memset(&p, 0, sizeof p);
    p.dwFlags = offset ? 0x8001 : 1;
    p.owner = reinterpret_cast<D2UnitStrc*>(sub_0000000140067500(reinterpret_cast<Unit_140067500*>(u)));
    p.skill = Skill(u);
    p.level = SkillLevel(u);
    p.castId = Context(u);
    const int& x = X(u);
    const int& y = Y(u);
    const int square = range * range;
    for (int i = -range; i <= range; ++i)
    {
        for (int j = -range; j <= range; ++j)
        {
            const int px = x + i, py = y + j;
            if (!Visible(square, px, py, Room(u), i, j))
                continue;
            auto pRoom = COLLISION_GetRoomBySubTileCoordinates(Room(u), px, py);
            if (!pRoom || Town(pRoom))
                continue;
            if (offset)
                p.nRange = (int)(Random(seed) % 25u) + offset - 12;
            p.x = x + i;
            p.y = y + j;
            p.missile = missiles[Limited(seed, count)];
            int roll = Random(seed) % 100u;
            if (roll < chance)
                MISSILE_CreateClientMissile(&p, 0);
        }
    }
}
