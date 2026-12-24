#include "D2Assert.h"
struct Seed_00000001400F5E10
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
    Seed_00000001400F5E10 seed;
    char a30[0xFC];
    int dwOwnerGUID;
    char a130[0x8D];
    unsigned char tableIndex;
};
struct Record_1400C5F30
{
    char a[0x4E];
    short first, last, third;
};
Record_1400C5F30* sub_00000001400C5F30(unsigned char, int); // 0x1400C5F30
int sub_00000001400F5E10(Seed_00000001400F5E10*, int, int); // 0x1400F5E10
// Complete primary SubmitOwnerRequest role; modern dwOwnerGUID plus two zero slots retained. Opaque ordinary client missile API, no body/clobber claim.
D2UnitStrc* sub_0000000140111270(D2UnitStrc* p0, int p1, int p2, int p3, int p4, int p5, int p6, int p7, int p8);   // 0x140111270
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
inline Record_1400C5F30* Record(D2UnitStrc* u)
{
    if (!u)
        return sub_00000001400C5F30(0, -1);
    return sub_00000001400C5F30(u->tableIndex, u->dwClassId);
}
extern "C" void* memset(void*, int, unsigned long long);
struct Unit_140067500;
struct Unit;
Unit* sub_0000000140067500(Unit_140067500*); // 0x140067500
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
void* sub_0000000140110210(D2MissileStrc*, int); // 0x140110210
// Full primary Missile.cpp3889, actual signed-short sub-missiles, full modern152B descriptor and real dwOwnerGUID field.
// 0x1401064C0
int sub_00000001401064C0(D2UnitStrc* u, D2UnitStrc* hit)
{
    auto tableIndex = Version(u);
    auto row = sub_00000001400C5F30(tableIndex, ClassId(u));
    if (!row)
        return 1;
    auto pOwner = reinterpret_cast<D2UnitStrc*>(sub_0000000140067500(reinterpret_cast<Unit_140067500*>(u)));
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
        sub_0000000140110210(&p, 0);
    }
    if (row->last >= 0)
    {
        p.missile = row->last;
        sub_0000000140110210(&p, 0);
    }
    if (row->third >= 0)
    {
        p.missile = row->third;
        sub_0000000140110210(&p, 0);
    }
    return 1;
}
