#include "D2Assert.h"
struct Seed_00000001400F5E10
{
    unsigned nLowSeed, nHighSeed;
};
struct Data
{
    char gap[0xC];
    short skill, level, total;
    char gap12[2];
    float current;
    int elapsed;
    char gap1C[0x14];
    int targetX, targetY;
};
struct sub_0000000140087B30_State;
struct Path;
struct Gfx;
struct Object140107760
{
    int type, classId, id, mode;
    Data* data;
    char gap18[0x10];
    Seed_00000001400F5E10 seed;
    char gap30[8];
    Path* path;
    char gap40[0x1C];
    int seqCurrent, seqPrevious;
    char gap64[0x14];
    Gfx* gfx;
    char gap80[0x28];
    sub_0000000140087B30_State* pAttachment;
    char gapB0[0x74];
    unsigned dwFlags, nFlags128;
    int extra;
    char gap130[0x8D];
    unsigned char version;
};
struct Record_1400C5F30
{
    char gap[0x32];
    short sound;
    char gap34[0xC];
    short sub0, sub1;
    char gap44[0x12];
    short prog;
    char gap58[0x24];
    int p0, p1, p2, p3, p4;
    char gap90[0xCD];
    char gap15E[0x4B];
    unsigned char start, stop;
};
Record_1400C5F30* sub_00000001400C5F30(unsigned char, int); // 0x1400C5F30
void MISSILE_CltDoCommon(Object140107760*, float);         // 0x14010EBA0
struct Unit_1400EE480;
struct Item_14011C0A0;
struct Owner_14011C0A0;
Item_14011C0A0* sub_000000014011C0A0(Unit_1400EE480* pOwner, int nIndex);   // 0x000000014011C0A0
void sub_00000001400EE480(void* pKey, Unit_1400EE480* pUnit, int bForce);   // 0x00000001400EE480
void sub_0000000140087B30(sub_0000000140087B30_State*);        // 0x140087B30
void CUNIT_RemoveServerSideUnit(int, int);                           // 0x140067750
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
void CUNIT_RemoveClientSideUnit(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067700
inline void CLIENT_RemoveUnit(int nUnitId, int nUnitType)
{
    CUNIT_RemoveClientSideUnit(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}
extern "C" float ceilf(float); // 0x141518C38
inline sub_0000000140087B30_State* ResetLight(Object140107760* u)
{
    D2_ASSERT(u);
    auto p = u->pAttachment;
    u->pAttachment = nullptr;
    return p;
}
// Full primary Missile.cppCltDoDefault: ordinary opaque local unit sound/pAttachment/registry APIs; no downstream bodies reconstructed.
__forceinline void Default(Object140107760* u)
{
    if (!u)
        return;
    auto row = sub_00000001400C5F30(u->version, u->classId);
    if (row && row->sound >= 0)
    {
        auto sound = ((void*)sub_000000014011C0A0((Unit_1400EE480*)((Owner_14011C0A0*)(reinterpret_cast<Unit_1400EE480*>(u))), row->sound));
        if (sound)
            sub_00000001400EE480(sound, reinterpret_cast<Unit_1400EE480*>(u), 0);
    }
    auto pAttachment = ResetLight(u);
    if (pAttachment)
        sub_0000000140087B30(pAttachment);
    if (u->dwFlags & 0x200000)
        CUNIT_RemoveServerSideUnit(u->id, u->type);
    else
        CLIENT_RemoveUnit(u->id, u->type);
}
inline int UnitType(Object140107760* u)
{
    if (!u)
        return 6;
    return u->type;
}
// Complete supported93847 1403BB0F0/1403BB1E0 frame helper layering; old file/line debug diagnostics are absent from these retail caller sites; actual current FOG asserts unchanged.
__forceinline int FramesLeft(Object140107760* u)
{
    if (!u || UnitType(u) != 3)
        return 0;
    auto d = u->data;
    if (!d)
        return 0;
    return (int)ceilf(d->current / 40.0f);
}
__forceinline int Remaining(Object140107760* u)
{
    if (!u || UnitType(u) != 3)
        return 0;
    auto d = u->data;
    if (!d)
        return 0;
    int remaining = FramesLeft(u);
    return d->total - remaining;
}
inline void SetElapsed(Object140107760* u, int n)
{
    if (u && u->type == 3 && u->data)
        u->data->elapsed = n;
}
struct Path
{
    union
    {
        unsigned precisionX;
        struct
        {
            unsigned short fracX, x;
        };
    };
    union
    {
        unsigned precisionY;
        struct
        {
            unsigned short fracY, y;
        };
    };
    char gap8[8];
    union
    {
        int staticX;
        struct
        {
            unsigned short targetX, targetY;
        };
    };
    int staticY;
    char gap18[0x30];
    unsigned dwFlags;
    char gap4C[0x24];
    Object140107760* target;
    char gap78[8];
    float direction, newDirection;
};
struct Motion
{
    int unused, x, y, z;
};
struct Gfx
{
    char gap[0x448];
    Motion* motion;
};
struct D2UnitStrc;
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
static_assert(sizeof(D2MissileStrc) == 152, "actual descriptor");
void* MISSILE_CreateClientMissile(D2MissileStrc*, int); // 0x140110210
struct Unit_140067500;
struct Unit;
Unit* sub_0000000140067500(Unit_140067500*); // 0x140067500
inline D2UnitStrc* Owner(Object140107760* u)
{
    return reinterpret_cast<D2UnitStrc*>(sub_0000000140067500(reinterpret_cast<Unit_140067500*>(u)));
}
inline int Skill(Object140107760* u)
{
    if (u && u->type == 3)
    {
        auto d = u->data;
        if (!d)
            return 0;
        return d->skill;
    }
    return 0;
}
inline int Level(Object140107760* u)
{
    if (u && u->type == 3)
    {
        auto d = u->data;
        if (!d)
            return 0;
        return d->level;
    }
    return 0;
}
inline int Extra(Object140107760* u)
{
    if (!u)
        return -1;
    return u->extra;
}
__forceinline int X(Object140107760* u)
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
__forceinline int Y(Object140107760* u)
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
inline Path* Dynamic(Object140107760* u)
{
    D2_ASSERT(u);
    D2_ASSERT(u->type != 5);
    return u->path;
}
inline int Entered(Path* p)
{
    if (p)
        return p->dwFlags & 8;
    return 0;
}
inline int* TargetXValue(Object140107760* u)
{
    if (!u || u->type != 3 || !u->data)
        return nullptr;
    return reinterpret_cast<int*>(reinterpret_cast<unsigned long long>(u->data) + 0x30);
}
inline int* TargetYValue(Object140107760* u)
{
    if (!u || u->type != 3 || !u->data)
        return nullptr;
    return reinterpret_cast<int*>(reinterpret_cast<unsigned long long>(u->data) + 0x34);
}
inline int TargetX(Object140107760* u)
{
    auto p = TargetXValue(u);
    if (p)
        return *p;
    return 0;
}
inline int TargetY(Object140107760* u)
{
    auto p = TargetYValue(u);
    if (p)
        return *p;
    return 0;
}
inline void SetTargetX(Object140107760* u, int n)
{
    auto p = TargetXValue(u);
    if (p)
        *p = n;
}
inline void SetTargetY(Object140107760* u, int n)
{
    auto p = TargetYValue(u);
    if (p)
        *p = n;
}
struct Unit_140237420;
int sub_0000000140237420(Unit_140237420*); // 0x140237420
int sub_00000001402374A0(D2UnitStrc*);     // 0x1402374A0
inline float Direction(Path* p)
{
    if (!p)
        return 0;
    return p->direction;
}
inline void SetDirection(Path* p, unsigned char direction)
{
    if (p)
    {
        const unsigned masked = direction & 63u;
        float value = float(masked);
        p->direction = value;
        p->newDirection = value;
    }
}
inline void PrecisionX(Object140107760* u, int n)
{
    D2_ASSERT(u->type != 5);
    u->path->precisionX = (unsigned)n;
}
inline void PrecisionY(Object140107760* u, int n)
{
    D2_ASSERT(u->type != 5);
    u->path->precisionY = (unsigned)n;
}
inline int MotionZ(Object140107760* u)
{
    auto g = u->gfx;
    if (g && g->motion)
        return g->motion->z >> 11;
    return 0;
}
// Source GfxUtil2159 shifts fixed-point input11 bits; unsigned intermediate defines the same Win64 stored bits for negative values without signed-left-shift UB.
inline void SetMotion(Object140107760* u, int z)
{
    const unsigned fixed = (unsigned)z << 11;
    auto g = u->gfx;
    if (g && g->motion)
    {
        auto m = g->motion;
        m->x = 0;
        m->y = 0;
        m->z = (int)fixed;
    }
}
struct Record_1401B7560
{
    char a0[0x84];
    char a88[0x114];
    int calc3;
    char a1A0[0x14C];
};
Record_1401B7560* sub_0000000140067390(unsigned char, int); // 0x140067390
struct Object_1401B5340;
int sub_000000014028D240(unsigned char, Object_1401B5340*, int, int, int);                  // 0x14028D240
D2UnitStrc* sub_0000000140111390(D2UnitStrc*, int, int, int, int, int, int, int, int, int); // 0x140111390
inline int Evaluate(unsigned char v, D2UnitStrc* u, int calc, int skill, int level)
{
    return sub_000000014028D240(v, reinterpret_cast<Object_1401B5340*>(u), calc, skill, level);
}
inline Seed_00000001400F5E10* UnitSeed(Object140107760* u)
{
    D2_ASSERT(u);
    return &u->seed;
}
__forceinline unsigned Random(Seed_00000001400F5E10* s)
{
    struct { unsigned long long v; } valueHeld;   // non-original: a one-member struct decides the register
    valueHeld.v = s->nHighSeed + 0x6AC690C5ll * s->nLowSeed;
    s->nLowSeed = (unsigned)valueHeld.v;
    s->nHighSeed = (unsigned)(valueHeld.v >> 32);
    return (unsigned)valueHeld.v;
}
__forceinline unsigned Limited(Seed_00000001400F5E10* s, int n)
{
    if (n <= 0)
        return 0;
    if ((n - 1) & n)
        return Random(s) % (unsigned)n;
    return Random(s) & (unsigned)(n - 1);
}
inline const int& Max(const int& a, const int& b)
{
    return a < b ? b : a;
}
inline int Add(int a, int b)
{
    return (int)((unsigned)a + (unsigned)b);
}
inline int Sub(int a, int b)
{
    return (int)((unsigned)a - (unsigned)b);
}
void SOUNDINST_PlaySound(int, void*, void*, void*, bool); // 0x1400F0180
// Full primary Missile4553 TimedBurst. Actual descriptor152/context+elapsed stamp and same full sound five-input API retained. Defined unsigned range/coordinate arithmetic preserves Win64 wrap for all bitpatterns; both real source-local descriptor lifetimes separate.
// 0x140100300
void sub_0000000140100300(Object140107760* u, float delta)
{
    unsigned char v;
    int id;
    if (!u)
    {
        v = 0;
        id = -1;
    }
    else
    {
        v = u->version;
        id = u->classId;
    }
    auto row = sub_00000001400C5F30(v, id);
    if (!row)
    {
        Default(u);
        return;
    }
    int frame = Remaining(u);
    if (row->sub0 >= 0 && frame == row->p0)
    {
        int x = X(u), y = Y(u);
        D2MissileStrc p = {};
        p.missile = row->sub0;
        p.dwFlags = 0x2001;
        p.owner = Owner(u);
        p.skill = Skill(u);
        p.level = Level(u);
        p.castId = Extra(u);
        p.x = x;
        p.y = y;
        MISSILE_CreateClientMissile(&p, 0);
        int range = row->p3;
        for (int i = 0; i < row->p2; ++i)
        {
            p.x = Add(Sub((int)Limited(&u->seed, (int)((unsigned)range * 2u + 1u)), range), x);
            p.y = Add(Sub((int)Limited(&u->seed, (int)((unsigned)range * 2u + 1u)), range), y);
            MISSILE_CreateClientMissile(&p, 0);
        }
    }
    if (row->sub1 >= 0 && frame == row->p1)
    {
        auto owner = reinterpret_cast<Object140107760*>(Owner(u));
        if (owner)
        {
            owner->nFlags128 |= 0x40000;
            D2MissileStrc p = {};
            p.dwFlags = 0x2000;
            p.missile = row->sub1;
            p.owner = reinterpret_cast<D2UnitStrc*>(owner);
            p.origin = reinterpret_cast<D2UnitStrc*>(u);
            p.skill = Skill(u);
            p.level = Level(u);
            p.castId = Extra(u);
            auto child = MISSILE_CreateClientMissile(&p, 0);
            if (child && row->prog > 0)
                SOUNDINST_PlaySound(row->prog, child, nullptr, nullptr, false);
        }
    }
    SetElapsed(u, Remaining(u));
    MISSILE_CltDoCommon(u, delta);
}
