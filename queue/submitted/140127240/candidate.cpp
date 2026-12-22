#include "D2Assert.h"
struct Seed_0000000140116E40
{
    unsigned low, high;
};
struct MissileData
{
    char a[0xC];
    short skill, level;
};
struct D2UnitStrc
{
    int type, dwClassId;
    char a8[8];
    MissileData* data;
    char a18[0x10];
    Seed_0000000140116E40 seed;
    char a30[0xFC];
    int dwOwnerGUID;
    char a130[0x8D];
    unsigned char tableIndex;
};
struct Record_1400DD730
{
    char a[0x4E];
    short first, last, third;
};
Record_1400DD730* sub_00000001400DD730(unsigned char, int); // 0x1400DD730
int sub_0000000140116E40(Seed_0000000140116E40*, int, int); // 0x140116E40
// Complete primary SubmitOwnerRequest role; modern dwOwnerGUID plus two zero slots retained. Opaque ordinary client missile API, no body/clobber claim.
D2UnitStrc* sub_0000000140132810(D2UnitStrc* p0, int p1, int p2, int p3, int p4, int p5, int p6, int p7, int p8);   // 0x140132810
inline unsigned char Version(D2UnitStrc* u)
{
    { if (!(u)) return 0; return u->tableIndex; }
}
inline int ClassId(D2UnitStrc* u)
{
    if (u)
        return u->dwClassId;
    return -1;
}
inline int Skill(D2UnitStrc* u)
{
    if (u && u->type == 3)
    {
        auto data = u->data;
        if (!data)
            return 0;
        return data->skill;
    }
    return 0;
}
inline int Level(D2UnitStrc* u)
{
    if (u && u->type == 3)
    {
        auto data = u->data;
        if (!data)
            return 0;
        return data->level;
    }
    return 0;
}
inline int Extra(D2UnitStrc* u)
{
    if (u)
        return u->dwOwnerGUID;
    return -1;
}
inline Record_1400DD730* Record(D2UnitStrc* u)
{
    if (!u)
        return sub_00000001400DD730(0, -1);
    return sub_00000001400DD730(u->tableIndex, u->dwClassId);
}
extern "C" void* memset(void*, int, unsigned long long);
struct Unit_14006EC60;
struct Unit;
Unit* sub_000000014006EC60(Unit_14006EC60*); // 0x14006EC60
struct D2MissileStrc
{
    unsigned flags;
    D2UnitStrc* pOwner;
    D2UnitStrc* pOrigin;
    D2UnitStrc* target;
    int missile, x, y, targetX, targetY, gfx, velocity, skill, level, loops;
    char payload48[0x20];
    int castId;
    char payload6C[4];
    int initializer, initArg, input9;
    char payload7C[0x1C];
};
void* sub_00000001401316E0(D2MissileStrc*, int); // 0x1401316E0
// Full primary Missile.cpp3889, actual signed-short sub-missiles, full modern152B descriptor and real dwOwnerGUID field.
// 0x140127240
int sub_0000000140127240(D2UnitStrc* u, D2UnitStrc* hit)
{
    auto tableIndex = Version(u);
    auto row = sub_00000001400DD730(tableIndex, ClassId(u));
    if (!row)
        return 1;
    auto pOwner = reinterpret_cast<D2UnitStrc*>(sub_000000014006EC60(reinterpret_cast<Unit_14006EC60*>(u)));
    if (!pOwner)
        return 1;
    D2MissileStrc p;
    memset(&p, 0, sizeof p);
    p.pOwner = pOwner;
    p.pOrigin = u;
    p.skill = Skill(u);
    p.level = Level(u);
    p.castId = Extra(u);
    if (row->first >= 0)
    {
        p.missile = row->first;
        sub_00000001401316E0(&p, 0);
    }
    if (row->last >= 0)
    {
        p.missile = row->last;
        sub_00000001401316E0(&p, 0);
    }
    if (row->third >= 0)
    {
        p.missile = row->third;
        sub_00000001401316E0(&p, 0);
    }
    return 1;
}
