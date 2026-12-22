#include "D2Assert.h"
struct PointU_14028BD30
{
    unsigned x, y;
};
struct PointI_14028BD30
{
    int x, y;
};
struct Path
{
    PointU_14028BD30 point;
};
struct Skill
{
    char a[0x20];
    int counter, p1;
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
    unsigned seedLow, seedHigh;
    char a30[8];
    Path* path;
    char a40[0xC];
    unsigned frame, frameCopy, seqSpeed;
    int counter, current, previous, frameCount;
    char a68[0x98];
    SkillList* pHolder;
    char a108[0x1C];
    unsigned dwFlagEx;
    int a128, dwOwnerGUID;
    char a130[0x8D];
    unsigned char tableIndex;
};
struct Record_1401B7560
{
    char a[0x31];
    unsigned char monAnim;
    char a32[0x52];
    int auraRange;
    char a88[0xB8];
    short missileA, missileB;
    char a144[0x28];
    int clientCalc;
};
Record_1401B7560* sub_000000014006CD90(unsigned char, int); // 0x000000014006CD90
struct Object_1402019A0;
int sub_00000001402C1610(unsigned char, Object_1402019A0*, int, int, int); // 0x00000001402C1610
int sub_00000001401B7730(D2UnitStrc*, int*, int*);                         // 0x00000001401B7730
// iblis: differs same actual Unit prefix as canonical target-coordinate helper.
struct Tables
{
    char a[0x1160];
    int missileCount;
};
struct D2DataTablesSlotStrc
{
    Tables* pDataTables;
    void* unused;
};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
__forceinline Tables* GetTables(unsigned char v)
{
    D2_ASSERT(v >= 1 && v <= 3);
    return g_aDataTables[v].pDataTables;
}
inline unsigned char Version(D2UnitStrc* u)
{
    if (!u)
        return 0;
    return u->tableIndex;
}
inline unsigned int Owner(D2UnitStrc* u)
{
    if (!u)
        return -1;
    return u->dwOwnerGUID;
}
inline Skill* Used(D2UnitStrc* u)
{
    D2_ASSERT(u);
    auto s = u->pHolder;
    if (!s)
        return nullptr;
    return s->used;
}
int MISSILE_CreateBurstAt(D2UnitStrc* p0, int p1, int p2, int p3, int p4, int p5, int p6, int p7, int p8, int p9);   // 0x0000000140122810
// Complete ordinary primary Missile.cpp6687 role; current ten-slot ABI adds actual ownerGUID as slot8, then original PerStep/Mult9/10. All actual inputs retained, opaque body.
// Complete primary Unknown004E1320.cpp25, current dataset/dwOwnerGUID projection only.
// 0x00000001401C2FA0
int SKILLS_CastMissileBurst(D2UnitStrc* u, int id, int level)
{
    auto v = Version(u);
    auto row = sub_000000014006CD90(v, id);
    if (!row)
        return 0;
    const int missile = row->missileA;
    if (missile < 0 || missile >= GetTables(v)->missileCount)
        return 0;
    if (u)
        u->dwFlagEx |= 0x40;
    int x, y;
    if (!sub_00000001401B7730(u, &x, &y))
        return 0;
    int count = sub_00000001402C1610(v, reinterpret_cast<Object_1402019A0*>(u), row->auraRange, id, level) - 6;
    if (count < 1)
        count = 1;
    int perStep = sub_00000001402C1610(v, reinterpret_cast<Object_1402019A0*>(u), row->clientCalc, id, level);
    MISSILE_CreateBurstAt(u, x, y, count, missile, id, level, Owner(u), perStep, 1);
    return 1;
}
