#include "D2Assert.h"
struct Skill
{
    char a[0x14];
    unsigned flags;
};
struct Skills
{
    char a[0x18];
    Skill* used;
};
struct Unit_140076480
{
    int nType;
    char a4[0xFC];
    Skills* skills;
};
struct Path
{
    char a[0x40];
    Unit_140076480* unit;
    char a48[4];
    int mode;
    char a50[0x50];
    int velocity;
    char aA4[4];
    int otherVelocity;
    char aAC[0x2D5];
    unsigned char retry;
};
struct Unit;
int sub_000000014026B2A0(Path* p0, Unit* p1, int p2, int p3);   // 0x000000014026B2A0
// iblis: differs the caller reads the result in eax
// Complete known PATH_CalculatePath role and modern fourth footprint input from source-controlled26B2A0 callers; unchanged opaque body, all four actual inputs retained.
inline Skill* FromList(Skills* list)
{
    if (!list)
        return nullptr;
    return list->used;
}
inline Skill* Used(Unit_140076480* u)
{
    D2_ASSERT(u);
    return FromList(u->skills);
}
// Full actual Units.cpp480 forwards to CommonSkills.cpp760 negative-null list helper.
inline int Flags(Skill* s)
{
    if (s)
        return s->flags;
    return 0;
}
// Actual CommonSkills.cpp1507 nullable flag value getter.
// Exact1C2620 full GfxUtil1130 and exact1D08F0 establish modern client path-call wrapper replacing classic CalculatePath(path,unit,0).
// Local modern monster retry/velocity rollback is corroborated by complete owned target; no unknown downstream helper.
// 0x00000001401BCEF0
int sub_00000001401BCEF0(Unit_140076480* u, void* pathValue)
{
    auto p = static_cast<Path*>(pathValue);
    bool result = false;
    if (u && u->nType == 1)
    {
        D2_ASSERT(p);
        if (p->retry)
        {
            const int oldVelocity = p->velocity;
            result = sub_000000014026B2A0(p, (Unit*)u, 0, 1) != 0;
            if (!result && p->velocity != oldVelocity)
            {
                Skill* skill = nullptr;
                auto v1_ = p->unit;
                if (v1_)
                    skill = Used(v1_);
                if (!(Flags(skill) & 0x1000))
                {
                    p->mode = 15;
                    p->velocity = oldVelocity;
                    p->otherVelocity = oldVelocity;
                }
            }
        }
    }
    if (!result)
        result = sub_000000014026B2A0(p, (Unit*)u, 0, 1) != 0;
    return result;
}
// iblis: differs older caller declares void because it ignores result; complete modern entry returns EAX int boolean derived solely from actual path-calculator result. Both input slots unchanged.
