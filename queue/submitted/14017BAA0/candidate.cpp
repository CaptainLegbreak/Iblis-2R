#include "D2Assert.h"
struct D2UnitStrc;
struct Object_1401B5340;
struct Path
{
    unsigned short r0, x, r4, y;
    char gap8[8];
    int staticX, staticY;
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
struct Skill;
struct List
{
    Skill* pOwner;
};
struct Unit_14017BAA0
{
    int type, cls, id, mode;
    MissileData* data;
    char gap18[0x10];
    Seed seed;
    char gap30[8];
    Path* path;
    char gap40[0xC0];
    List* skills;
    char gap108[0x1C];
    unsigned flags;
    char gap128[4];
    int castId;
    char gap130[0x8D];
    unsigned char version;
};
struct Record_1401B7560
{
    short id;
    char prefix[0x82];
    int rangeCalc;
    char gap88[0xB8];
    short missileA, missileB, missileC;
    char gap146[0x26];
    int clientCalc[3];
    char gap178[0x18];
    int calc0, calc1;
    char gap198[0x20];
    int params[8];
};
Record_1401B7560* sub_0000000140067390(unsigned char, int); // 0x140067390
// iblis: differs same actual Skills record fields range84/missile140/142/calc190/194.
int sub_0000000140180A70(Unit_14017BAA0*, int*, int*); // 0x140180A70
// iblis: differs actual Unit_14017BAA0 prefix identity, complete source-known target position API opaque.
int sub_000000014028D240(unsigned char, Object_1401B5340*, int, int, int); // 0x14028D240
struct D2MissileStrc
{
    unsigned flags;
    D2UnitStrc *owner, *origin, *target;
    int missile, x, y, targetX, targetY, gfx, velocity, skill, level, loops;
    unsigned unused48, unused4C;
    int frame, activate, attack, range, light;
    char gap64[4];
    int castId;
    char gap6C[4];
    int initializer, initArg;
    char payload78[0x20];
};
static_assert(sizeof(D2MissileStrc) == 0x98, "actual standard spawn descriptor");
void* MISSILE_CreateClientMissile(D2MissileStrc*, int); // 0x140110210
// Known modern local CreateClientMissile API, observed second zero input preserved.
inline unsigned char Version(Unit_14017BAA0* u)
{
    if (!u)
        return 0;
    return u->version;
}
inline int Evaluate(unsigned char v, Unit_14017BAA0* u, int calc, int id, int level)
{
    return sub_000000014028D240(v, reinterpret_cast<Object_1401B5340*>(u), calc, id, level);
}
__forceinline int X(Unit_14017BAA0* u)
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
__forceinline int Y(Unit_14017BAA0* u)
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
// iblis: differs actual16B slots/missileCount1128.
__forceinline int Count(unsigned char v)
{
    D2_ASSERT(v >= 1 && v <= 3);
    return g_aDataTables[v].t->missileCount;
}
struct Unit_14006C8A0;
struct Room_14006C8A0;
Room_14006C8A0* sub_000000014006C8A0(Unit_14006C8A0*); // 0x14006C8A0
int sub_00000001401B4790(Unit_14017BAA0*, int);                  // 0x1401B4790
// iblis: differs the same record under this unit's own type name
inline int Type(Unit_14017BAA0* u)
{
    if (!u)
        return 6;
    return u->type;
}
inline unsigned Guid(Unit_14017BAA0* u)
{
    if (!u)
        return ~0u;
    return static_cast<unsigned>(u->id);
}
inline int* TargetXValue(Unit_14017BAA0* u)
{
    if (Type(u) != 3 || !u->data)
        return nullptr;
    return &u->data->targetX;
}
inline int* TargetYValue(Unit_14017BAA0* u)
{
    if (Type(u) != 3 || !u->data)
        return nullptr;
    return &u->data->targetY;
}
inline void TargetX(Unit_14017BAA0* u, int v)
{
    auto p = TargetXValue(u);
    if (p)
        *p = v;
}
inline void TargetY(Unit_14017BAA0* u, int v)
{
    auto p = TargetYValue(u);
    if (p)
        *p = v;
}
struct Skill
{
    Record_1401B7560* record;
    Skill* pNextSkill;
    int mode;
    unsigned flags;
    int cachedX, cachedY, counter, param1, param2, param3, param4;
    unsigned short aux, res;
    char gap38[8];
    int level, bonus, quantity, owner, charges, bExcluded;
};
// Full primary SKILLS_GetHighestLevelSkillFromSkillId653, modern exclude4C retained. Explicit equivalent source decisions preserve original pOwner-null/owner preference.
inline Skill* Highest(Unit_14017BAA0* u, int id)
{
    D2_ASSERT(u);
    auto list = u->skills;
    if (!list)
        return nullptr;
    auto s = list->pOwner;
    if (!s)
        return nullptr;
    Skill* best = nullptr;
    for (; s; s = s->pNextSkill)
    {
        if (s->record->id != id || s->bExcluded)
            continue;
        if (!best)
            best = s;
        else if (s->owner == -1)
            best = s;
        else if (best->owner != -1 && s->level > best->level)
            best = s;
    }
    return best;
}
inline unsigned long long Random(Seed* s)
{
    unsigned long long nNew = s->low * 0x6AC690C5ull + s->high;
    s->high = *(unsigned int*)((char*)&nNew + 4);
    s->low = *(unsigned int*)&nNew;
    return s->low;
}
inline unsigned int Limited(Seed* s, const int& max)
{
    if (max <= 0)
        return 0;
    if ((max - 1) & max)
        return (unsigned int)Random(s) % (unsigned int)max;
    return (unsigned int)Random(s) & (max - 1);
}
void* sub_0000000140111390(Unit_14017BAA0*, int, int, int, int, int, int, int, int, int); // 0x140111390
// iblis: differs the same record under this unit's own type name
// Inferred ordinary extracted local offset-request wrapper from complete primary Scatter call: actual ten inputs include modern actor castId atslot9 before range10. No body/clobber reconstruction.
// Complete primary SkillDesc004E1FF0.cpp632, all RNG draws/source checks and callback inputs retained.
// 0x14017BAA0
int sub_000000014017BAA0(Unit_14017BAA0* u, int id, int level)
{
    auto v = Version(u);
    auto row = sub_0000000140067390(v, id);
    if (!row)
        return 0;
    int missile = sub_00000001401B4790(u, id);
    if (missile < 0 || missile >= Count(v))
        return 0;
    auto skill = Highest(u, id);
    if (!skill)
        return 0;
    int frequency = Evaluate(v, u, row->clientCalc[0], id, level);
    if (frequency <= 0)
        return 0;
    int spread = Evaluate(v, u, row->clientCalc[1], id, level);
    if (spread <= 0)
        return 0;
    int range = Evaluate(v, u, row->clientCalc[2], id, level);
    if (range <= 0)
        return 0;
    int counter = skill->param1;
    skill->param1 = static_cast<int>(static_cast<unsigned>(counter) + 1u);
    if (!(counter % frequency))
    {
        auto seed = &u->seed;
        if (!seed)
            return 0;
        int unitX = X(u);
        const int width = 2 * spread + 1;
        int x = static_cast<int>(Limited(seed, width)) - spread;
        x += unitX;
        int unitY = Y(u);
        int y = static_cast<int>(Limited(seed, width)) - spread;
        y += unitY;
        int r = Limited(seed, range);
        sub_0000000140111390(u, missile, 0, 0, x, y, id, level, u->castId, r);
    }
    return 1;
}
