#include "D2Assert.h"

extern "C" float ceilf(float); // 0x1415A72F8

struct Object140128690;
struct Path;
struct Gfx;
struct Data
{
    char gap00[0xC];                         // 0x00
    short skill;                             // 0x0C
    short level;                             // 0x0E
    short total;                             // 0x10
    char gap12[2];                           // 0x12
    float current;                           // 0x14
    int elapsed;                             // 0x18
    char gap1C[0x14];                        // 0x1C
    int field30;                             // 0x30
    int field34;                             // 0x34
};
struct Seed_0000000140116E40
{
    unsigned nLowSeed;                       // 0x00
    unsigned nHighSeed;                      // 0x04
};
struct SkillListStrc
{
    char gap00[0x18];                        // 0x00
    void* pSkill;                            // 0x18
};
struct SkillStrc
{
    char gap00[0x14];                        // 0x00
    unsigned flags;                          // 0x14
};
struct Object140128690
{
    int type;                                // 0x00
    unsigned classId;                        // 0x04
    unsigned char field8;                    // 0x08
    char gap09[7];                           // 0x09
    Data* data;                              // 0x10
    char gap18[0x10];                        // 0x18
    Seed_0000000140116E40 seed;              // 0x28
    char gap30[8];                           // 0x30
    Path* path;                              // 0x38
    char gap40[0x1C];                        // 0x40
    int seqCurrent;                          // 0x5C
    int seqPrevious;                         // 0x60
    char gap64[0x14];                        // 0x64
    Gfx* gfx;                                // 0x78
    char gap80[0x80];                        // 0x80
    SkillListStrc* pSkills;                  // 0x100
    char gap108[0x1C];                       // 0x108
    unsigned flags;                          // 0x124
    unsigned flagsEx;                        // 0x128
    int extra;                               // 0x12C
    char gap130[0x8D];                       // 0x130
    unsigned char version;                   // 0x1BD
};
struct Motion
{
    volatile int flags;                               // 0x00
    char gap04[0xC];                         // 0x04
    unsigned long long field10;              // 0x10
    int field18;                             // 0x18
};
struct Gfx
{
    char gap00[0x448];                       // 0x000
    Motion* pMotion;                         // 0x448
};
struct Path
{
    union
    {
        unsigned precisionX;
        struct
        {
            unsigned short fracX;
            unsigned short x;
        };
    };                                       // 0x00
    union
    {
        unsigned precisionY;
        struct
        {
            unsigned short fracY;
            unsigned short y;
        };
    };                                       // 0x04
    char gap08[8];                           // 0x08
    union
    {
        int staticX;
        struct
        {
            unsigned short targetX;
            unsigned short targetY;
        };
    };                                       // 0x10
    int staticY;                             // 0x14
    char gap18[0x28];                        // 0x18
    Object140128690* pOwner;                 // 0x40
    char gap48[4];                           // 0x48
    int field4C;                             // 0x4C
    char gap50[0x20];                        // 0x50
    Object140128690* target;                 // 0x70
    char gap78[8];                           // 0x78
    float direction;                         // 0x80
    float newDirection;                      // 0x84
    char gap88[0x18];                        // 0x88
    int fieldA0;                             // 0xA0
    int fieldA4;                             // 0xA4
    int fieldA8;                             // 0xA8
};

Object140128690* sub_000000014006E4F0(int nUnitId, int nUnitType); // 0x14006E4F0
int sub_000000014026B2A0(Path* pPath, Object140128690* pUnit, int nArg3, int nArg4); // 0x14026B2A0
void sub_00000001401300B0(Object140128690* u, float delta); // 0x1401300B0

__forceinline int* TargetXValue(Object140128690* u)
{
    if (!u || u->type != 3 || !u->data)
        return nullptr;
    return reinterpret_cast<int*>(reinterpret_cast<unsigned long long>(u->data) + 0x30);
}
__forceinline int* TargetYValue(Object140128690* u)
{
    if (!u || u->type != 3 || !u->data)
        return nullptr;
    return reinterpret_cast<int*>(reinterpret_cast<unsigned long long>(u->data) + 0x34);
}
__forceinline int TargetX(Object140128690* u, int zero)
{
    auto p = TargetXValue(u);
    if (p)
        return *p;
    return zero;
}
__forceinline int TargetY(Object140128690* u, int zero)
{
    auto p = TargetYValue(u);
    if (p)
        return *p;
    return zero;
}
__forceinline void SetTargetY(Object140128690* u, int n)
{
    auto p = TargetYValue(u);
    if (p)
        *p = n;
}
__forceinline Path* Dynamic(Object140128690* u)
{
    D2_ASSERT(u);
    D2_ASSERT(u->type != 5);
    return u->path;
}
__forceinline int X(Object140128690* u, int zero)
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
        return zero;
    }
}
__forceinline int Y(Object140128690* u, int zero)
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
        return zero;
    }
}
__forceinline unsigned Random(Seed_0000000140116E40* s)
{
    struct
    {
        unsigned long long v;
    } valueHeld;
    valueHeld.v = s->nHighSeed + 0x6AC690C5ll * s->nLowSeed;
    s->nLowSeed = (unsigned)valueHeld.v;
    s->nHighSeed = (unsigned)(valueHeld.v >> 32);
    return (unsigned)valueHeld.v;
}
__forceinline int HasFlag1000(Path* p)
{
    auto owner = p->pOwner;
    if (!owner)
        return 0;
    auto skills = owner->pSkills;
    if (!skills)
        return 0;
    auto active = static_cast<SkillStrc*>(skills->pSkill);
    if (!active)
        return 0;
    return (active->flags & 0x1000u) != 0;
}
__forceinline void SetPathDefaults(Path* p)
{
    if (p->fieldA0 != 0xF00)
        p->field4C = 0xF;
    p->fieldA0 = 0xF00;
    p->fieldA8 = 0xF00;
}
__forceinline Motion* GetMotion(Object140128690* u)
{
    auto g = u->gfx;
    if (!g)
        return nullptr;
    return g->pMotion;
}

// 0x000000014012D0F0
void sub_000000014012D0F0(Object140128690* u, float delta)
{
    D2_ASSERT(u);
    int zero = 0;
    int state = TargetY(u, zero);
    Path* path = Dynamic(u);
    if (path)
    {
        auto other = sub_000000014006E4F0(TargetX(u, zero), 3);
        if (other)
        {
            int otherValue = TargetX(other, zero);
            if (state != otherValue && otherValue >= 2 && Random(&u->seed) % 25 == 0)
            {
                SetTargetY(u, otherValue);
                if (otherValue == 2)
                {
                    if (!HasFlag1000(path))
                        SetPathDefaults(path);
                    path->staticX = 0x170C3B1F;
                    path->target = (Object140128690*)zero;
                    sub_000000014026B2A0(path, u, 0, 1);
                }
            }
            else if (state == 0)
            {
                if (Random(&u->seed) % 10 == 0)
                {
                    SetTargetY(u, 1);
                    auto motion = GetMotion(u);
                    if (motion)
                    {
                        unsigned int flags = motion->flags;
                        flags = (flags & ~1u) | 8u;
                        motion->flags = flags;
                    }
                    if (!HasFlag1000(path))
                        SetPathDefaults(path);
                    if (Random(&u->seed) & 1)
                    {
                        auto m = GetMotion(u);
                        if (m)
                        {
                            m->field10 = zero;
                            m->field18 = 0x800;
                        }
                    }
                }
            }
            else if (state == 1)
            {
                int dx = X(u, zero) - X(other, zero);
                int dy = Y(u, zero) - Y(other, zero);
                if (u->field8 & 2)
                {
                    dx = -dx;
                    dy = -dy;
                }
                if (dx != 0 || dy != 0)
                {
                    int targetY = Y(u, zero) + dx;
                    int targetX = X(u, zero) - dy;
                    path->targetY = (unsigned short)targetY;
                    path->targetX = (unsigned short)targetX;
                    path->target = (Object140128690*)zero;
                    sub_000000014026B2A0(path, u, 0, 1);
                }
            }
            if (u->type == 3)
            {
                auto d = u->data;
                if (d)
                {
                    int left = (int)ceilf(d->current / 40.0f);
                    d->elapsed = d->total - left;
                }
            }
        }
    }
    sub_00000001401300B0(u, delta);
}
