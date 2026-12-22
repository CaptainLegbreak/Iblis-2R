#include "D2Assert.h"
struct Record_1401B7560
{
    short id;
    char a2[0x4C];
    short srvDo;
};
struct Skill
{
    Record_1401B7560* row;
    Skill* next;
    unsigned a10, flags;
};
struct Skills
{
    Skill* first;
    void *left, *right;
    Skill* used;
};
struct Stats
{
    char a[0x1C];
    int flags;
    char b[0xB10];
    unsigned stateFlags;
};
struct D2UnitStrc
{
    int dwUnitType;
    char a4[0x84];
    Stats* stats;
    char a90[0x70];
    Skills* pHolder;
    char a108[0xB5];
    unsigned char tableIndex;
};
struct D2StatListStrc;
struct Unit_1401D5920;
Record_1401B7560* sub_000000014006CD90(unsigned char, int); // 0x000000014006CD90
void sub_00000001401D5920(Unit_1401D5920*, int);            // 0x00000001401D5920
int sub_00000001401D2A20(D2UnitStrc*, int, int);            // 0x00000001401D2A20
void sub_00000001401D1810(D2UnitStrc*, Skill*);             // 0x00000001401D1810
// Modern entry passes current used Skill pointer instead of classic numeric id; opaque ordinary EndLoopSound API.
struct Tables
{
    char a[0x2D0];
    int stateCount;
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
inline Skill* Used(D2UnitStrc* u)
{
    D2_ASSERT(u);
    { if (!(u->pHolder)) return nullptr; return u->pHolder->used; }
}
inline bool HasMove(D2UnitStrc* u)
{
    switch (u->dwUnitType)
    {
    case 0:
    case 1:
    case 3:
        if (GetTables(u->tableIndex)->stateCount > 18)
        {
            auto s = u->stats;
            return s && s->flags < 0 && (s->stateFlags & 0x40000) != 0;
        }
    default:
        return false;
    }
    return false;
}
// Complete primary Skills.cpp2256. Modern dataset-leading callback ABI differs from old callback declaration in 1BC660; old state/list remain formal but unused.
// 0x00000001401BC4F0
void sub_00000001401BC4F0(unsigned char tableIndex, D2UnitStrc* u, int state, D2StatListStrc* list)
{
    auto skill = Used(u);
    if (!skill)
        return;
    if (HasMove(u))
        return;
    if (skill->flags & 2)
        return;
    const int id = skill->row->id;
    auto row = sub_000000014006CD90(tableIndex, id);
    if (!row)
        return;
    switch (row->srvDo)
    {
    case 67:
        sub_00000001401D5920(reinterpret_cast<Unit_1401D5920*>(u), id);
        break;
    case 76:
        sub_00000001401D2A20(u, id, 0);
        break;
    case 77:
    case 78:
        sub_00000001401D1810(u, Used(u));
        break;
    }
}
// iblis: differs actual entry reads dataset CL and Unit RDX before any call, unlike older incomplete callback declaration; original state/list retained in slots3/4.

// Current skill-do numbering differs:76 invokes exact collision-finish routine;77/78 invokes skill-pointer sound/end routine. All current branches/inputs retained.
