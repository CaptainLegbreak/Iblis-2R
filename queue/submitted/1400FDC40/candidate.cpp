#include "D2Assert.h"
extern "C" void* __cdecl memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
#pragma pack(push, 4)
union Seed_00000001400F5E10 {
    struct
    {
        unsigned nLowSeed, nHighSeed;
    };
    unsigned long long value;
};
#pragma pack(pop)
struct MissileData
{
    char p0[0xC];
    short skill, level;
};
struct Path
{
    unsigned short fractionX, x, fractionY, y;
    char p8[8];
    int staticX, staticY;
};
struct Vector
{
    int x, y, z;
};
struct Motion
{
    int p0;
    Vector a, b;
};
struct Graphics
{
    char p0[0x448];
    Motion* motion;
};
struct D2UnitStrc
{
    int type, cls, id, mode;
    MissileData* data;
    char p18[0x10];
    Seed_00000001400F5E10 seed;
    char p30[8];
    Path* path;
    char p40[0x38];
    Graphics* p78Holder;
    char p80[0xAC];
    unsigned dwOwnerGUID;
    char p130[0x8D];
    unsigned char version;
};
struct Record_1400C5F30
{
    char p0[0x40];
    short cltSub;
    char p42[0x3A];
    int cltParam[2];
    char p84[0x148];
};
struct D2ActiveRoomStrc;
Record_1400C5F30* sub_00000001400C5F30(unsigned char, int);                           // 0x00000001400C5F30
int sub_00000001400F5E10(Seed_00000001400F5E10*, int, int);                                            // 0x00000001400F5E10
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*);                                         // 0x0000000140237CA0
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc*, int, int); // 0x0000000140255D60
unsigned short sub_0000000140263330(D2ActiveRoomStrc*, int, int, int);                // 0x0000000140263330
void PARTICLE_ResetGfxMotion(D2UnitStrc*);                                            // 0x00000001400B25E0
struct D2MissileStrc
{
    unsigned dwFlags;
    D2UnitStrc *owner, *origin, *target;
    int missile, x, y, targetX, targetY, gfx, velocity, skill, level, loops;
    char payload48[0x20];
    int castId;
    char payload6C[4];
    int initializer, initArg, input9;
    char payload7C[0x1C];
};
static_assert(sizeof(D2MissileStrc) == 0x98, "missile request");
void* MISSILE_CreateClientMissile(D2MissileStrc*, int); // 0x0000000140110210
__forceinline Seed_00000001400F5E10* GetSeed(D2UnitStrc* u)
{
    D2_ASSERT(u);
    return &u->seed;
}
__forceinline unsigned Roll(Seed_00000001400F5E10* s)
{
    unsigned long long nNew = s->nLowSeed * 0x6AC690C5ull + s->nHighSeed;
    s->nHighSeed = *(unsigned int*)((char*)&nNew + 4);
    s->nLowSeed = *(unsigned int*)&nNew;
    return s->nLowSeed;
}
__forceinline unsigned Limited(Seed_00000001400F5E10* s, int maximum)
{
    if (maximum <= 0)
        return 0;
    if ((maximum - 1) & maximum)
        return unsigned(Roll(s)) % unsigned(maximum);
    return unsigned(Roll(s) & unsigned(maximum - 1));
}
__forceinline unsigned char Version(D2UnitStrc* u)
{
    if (!u)
        return 0;
    return u->version;
}
inline int Skill(D2UnitStrc* u)
{
    if (!u || u->type != 3)
        return 0;
    auto d = u->data;
    if (!d)
        return 0;
    return d->skill;
}
inline int Level(D2UnitStrc* u)
{
    if (!u || u->type != 3)
        return 0;
    auto d = u->data;
    if (!d)
        return 0;
    return d->level;
}
inline int CastId(D2UnitStrc* u)
{
    if (!u)
        return -1;
    return u->dwOwnerGUID;
}
__forceinline int X(D2UnitStrc* u)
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
__forceinline int Y(D2UnitStrc* u)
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
__forceinline Motion* GetMotion(D2UnitStrc* u)
{
    auto graphics = u->p78Holder;
    return graphics ? graphics->motion : nullptr;
}
__forceinline void SetA(D2UnitStrc* u, int x, int y, int z)
{
    auto m = GetMotion(u);
    if (m)
    {
        m->a.x = x << 11;
        m->a.y = y << 11;
        m->a.z = z << 11;
    }
}
__forceinline void SetB(D2UnitStrc* u, int x, int y, int z, const int& shift)
{
    auto m = GetMotion(u);
    if (m)
    {
        if (shift)
        {
            m->b.x = x << 11;
            m->b.y = y << 11;
            m->b.z = z << 11;
        }
        else
        {
            m->b.x = x;
            m->b.y = y;
            m->b.z = z;
        }
    }
}
inline int Blocked(D2ActiveRoomStrc* r, int x, int y, int m)
{
    return sub_0000000140263330(r, x, y, m);
}
// The collision mask at a place of a room; everything is set where there is no room.
inline int COLLISION_CheckMask(D2ActiveRoomStrc* pRoom, int x, int y, int nMask)
{
    if (!pRoom)
        return 0xFFFF;
    return sub_0000000140263330(pRoom, x, y, nMask);
}
// Creates a missile at a random free place within the radius, in up to four tries.
// 0x00000001400FDC40
void MISSILE_SpawnMissileInRadius(D2UnitStrc* owner, D2UnitStrc* unit, int missile, int radius)
{
    unsigned char version = Version(unit);
    auto row = sub_00000001400C5F30(version, missile);
    if (!row)
        return;
    if (!UNITS_GetRoom(unit))
        return;
    if (row->cltSub > missile)
    {
        missile = sub_00000001400F5E10(GetSeed(unit), missile, row->cltSub);
        row = sub_00000001400C5F30(version, missile);
        if (!row)
            return;
    }
    D2MissileStrc request;
    memset(&request, 0, sizeof(request));
    request.dwFlags = 1;
    request.owner = owner;
    request.missile = missile;
    request.skill = Skill(unit);
    request.level = Level(unit);
    request.castId = int(CastId(unit));
    const int square = radius * radius;
    int tries = 0;
    while (tries < 4)
    {
        ++tries;
        int x = int(Limited(GetSeed(unit), 2 * radius + 1)) - radius;
        int y = int(Limited(GetSeed(unit), 2 * radius + 1)) - radius;
        if (x * x + y * y > square)
            continue;
        x += X(unit);
        y += Y(unit);
        auto room = COLLISION_GetRoomBySubTileCoordinates(UNITS_GetRoom(unit), x, y);
        if (COLLISION_CheckMask(room, x, y, 1))
            continue;
        request.x = x;
        request.y = y;
        auto child = static_cast<D2UnitStrc*>(MISSILE_CreateClientMissile(&request, 0));
        if (child)
        {
            PARTICLE_ResetGfxMotion(child);
            if (radius == 6)
            {
                SetA(child, 0, 0, 2 * row->cltParam[0]);
                SetB(child, 0, 0, 2 * -row->cltParam[1], 1);
            }
            else
            {
                SetA(child, 0, 0, row->cltParam[0]);
                SetB(child, 0, 0, -row->cltParam[1], 1);
            }
            return;
        }
    }
}
