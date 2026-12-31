#include "D2Assert.h"
struct PointU_140244D00
{
    unsigned x, y;
};
struct PointI_140244D00
{
    int x, y;
};
struct Path
{
    PointU_140244D00 point;
};
struct Skill
{
    char a[0x20];
    int counter, nParam1;
};
struct SkillList
{
    char a[0x18];
    Skill* used;
};
struct D2UnitStrc
{
    int type, cls, id, mode;
    void* data;
    char a18[0x10];
    unsigned nLowSeed, nHighSeed;
    char a30[8];
    Path* path;
    char a40[0xC];
    unsigned frame, frameCopy, seqSpeed;
    int counter, current, previous, frameCount;
    char a68[0x98];
    SkillList* skills;
    char a108[0x1C];
    unsigned flags;
    int a128, dwOwnerGUID;
    char a130[0x8D];
    unsigned char version;
};
struct Record_1401B7560
{
    char a[0x31];
    unsigned char monAnim;
    char a32[0x52];
    int auraRange;
    char a88[0xB8];
    short missileA, wCltMissileB;
    char a144[0x28];
    int clientCalc;
};
Record_1401B7560* sub_0000000140067390(unsigned char, int); // 0x0000000140067390
struct Object_1401B5340;
int sub_000000014028D240(unsigned char, Object_1401B5340*, int, int, int); // 0x000000014028D240
// noalias (non-original): link-time code generation knew that it writes nothing but the two places it is given.
__declspec(noalias) int sub_0000000140180A70(D2UnitStrc*, int*, int*); // 0x0000000140180A70
// iblis: differs same actual Unit prefix as canonical target-coordinate helper.
struct Tables
{
    char a[0x1128];
    int missileCount;
};
struct D2DataTablesSlotStrc
{
    Tables* tables;
    void* unused;
};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0
__forceinline Tables* GetTables(unsigned char v)
{
    D2_ASSERT(v >= 1 && v <= 3);
    return g_aDataTables[v].tables;
}
inline unsigned char Version(D2UnitStrc* u)
{
    if (!u)
        return 0;
    return u->version;
}
inline int Owner(D2UnitStrc* u)
{
    if (!u)
        return -1;
    return u->dwOwnerGUID;
}
inline Skill* Used(D2UnitStrc* u)
{
    D2_ASSERT(u);
    auto s = u->skills;
    if (!s)
        return nullptr;
    return s->used;
}
void sub_0000000140244D00(PointU_140244D00, PointU_140244D00, PointI_140244D00*, unsigned*); // 0x0000000140244D00
struct Mover_140225230;
void sub_0000000140225230(Mover_140225230*, float); // 0x0000000140225230
inline void Direction(D2UnitStrc* u, int x, int y)
{
    D2_ASSERT(u);
    D2_ASSERT(u->type != 5);
    auto path = u->path;
    if (path)
    {
        PointU_140244D00 target = {unsigned(x) * 65536u + 0x8000, unsigned(y) * 65536u + 0x8000};
        PointI_140244D00 step;
        unsigned direction;
        sub_0000000140244D00(path->point, target, &step, &direction);
        float value = static_cast<float>(static_cast<unsigned char>(direction));
        sub_0000000140225230(reinterpret_cast<Mover_140225230*>(path), value);
    }
}
void* SKILLS_CltCreateSkillMissile(void*, int, void*, int, int, int, int, unsigned char, int); // 0x000000014017D3A0
struct Clock
{
    char a[8];
    unsigned ticks;
};
extern Clock* clock; // 0x0000000141D22448
// iblis: differs the client clock, of which only its tick count is read here
extern const int gaMissileVelocityPair[6] = {-2, -1, 0, 1, 2, 0}; // 0x0000000141633648
inline unsigned Roll(D2UnitStrc* u)
{
    unsigned long long nNew = u->nLowSeed * 0x6AC690C5ull + u->nHighSeed;
    u->nHighSeed = *(unsigned int*)((char*)&nNew + 4);
    u->nLowSeed = *(unsigned int*)&nNew;
    return u->nLowSeed;
}
// Casts a pair of missiles at the target place: one of the two at random, at most once in 120 ticks.
// 0x000000014017D630
int SKILLS_CltDoMissilePair(D2UnitStrc* u, int id, int level)
{
    auto skill = Used(u);
    if (!skill)
        return 0;
    if (unsigned(skill->nParam1) > clock->ticks)
        return 0;
    auto v = Version(u);
    auto row = sub_0000000140067390(v, id);
    if (!row)
        return 0;
    int a = row->missileA;
    if (a < 0 || a >= GetTables(v)->missileCount)
        return 0;
    const int b = row->wCltMissileB;
    int x, y;
    if (!sub_0000000140180A70(u, &x, &y))
        return 0;
    Direction(u, x, y);
    int missile = a;
    if (b > 0 && (Roll(u) & 1))
        missile = b;
    SKILLS_CltCreateSkillMissile(u, missile, const_cast<int*>(gaMissileVelocityPair), x, y, id, level, false, skill->counter);
    ++skill->counter;
    skill->nParam1 = clock->ticks + 120;
    return 1;
}
