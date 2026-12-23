#include "D2Assert.h"
struct D2GameStrc;struct StatList;
struct D2UnitStrc{int type;char gap4[8];int mode;char gap10[0xC8];D2GameStrc*game;char gapE0[0x44];unsigned flags,flagsEx;};
struct Unit;
extern const char g_00000001415F6C40[]; // 0x1415F6C40
void sub_00000001403C9CA0(void*,Unit*,int,int); // 0x1403C9CA0
void sub_000000014029D1C0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x000000014029D1C0
struct Unit_1401BCFE0;
int sub_000000014029D850(Unit_1401BCFE0*,int); // 0x14029D850
void Animation(D2UnitStrc*,const char*,int); // 0x14027FE50
void sub_000000014028F7C0(D2UnitStrc*,bool); // 0x14028F7C0
// iblis: differs this caller sets only dl
void sub_00000001403640F0(D2GameStrc*,D2UnitStrc*); // 0x1403640F0
inline int Dead(D2UnitStrc* u)
{
    if (!u)
        return 1;
    if (u->flags & 0x10000)
        return 1;
    switch (u->type)
    {
    case 0:
        return u->mode == 0 || u->mode == 17;
    case 1:
        return u->mode == 0 || u->mode == 12;
    default:
        return (u->flagsEx & 0x4000000) != 0;
    }
}
struct StatNode_140393600
{
    char unk0x00[0x20];
    int nState;                             // 0x20
    char unk0x24[0x68 - 0x24];
    StatNode_140393600* pNext;              // 0x68
};
struct StatRoot_140393600
{
    char unk0x00[0x1C];
    int nFlags;                             // 0x1C, negative for a root list
    char unk0x20[0xD0 - 0x20];
    StatNode_140393600* pFirst;             // 0xD0
};
bool sub_0000000140393590(unsigned char nVersion, D2UnitStrc* pUnit, int nState, StatList* pList);   // 0x0000000140393590
// iblis: differs the third argument is the state's number, which this function does not read

inline int CountState_140393600(D2UnitStrc* pUnit, int nState)
{
    StatRoot_140393600* pRoot = *(StatRoot_140393600**)((char*)pUnit + 0x88);
    if (!pRoot || pRoot->nFlags >= 0)
        return -1;
    int nCount = 0;
    for (StatNode_140393600* p = pRoot->pFirst; p; p = p->pNext)
    {
        if (p->nState == nState)
            ++nCount;
    }
    return nCount;
}

// Removes the state's list, then, once no other list carries the state, clears it and refreshes the unit's passives.
// 0x0000000140393600
void sub_0000000140393600(unsigned char nVersion, D2UnitStrc* pUnit, int nState, StatList* pList)
{
    sub_0000000140393590(nVersion, pUnit, nState, pList);
    D2_ASSERT(pUnit);
    sub_00000001403C9CA0(nullptr, reinterpret_cast<Unit*>(pUnit), 1, nState);
    if (Dead(pUnit) && sub_000000014029D850(reinterpret_cast<Unit_1401BCFE0*>(pUnit), nState))
        return;
    if (CountState_140393600(pUnit, nState) != 0)
        return;
    sub_000000014029D1C0((D2UnitStrc*)pUnit, nState, 0);
    Animation(pUnit, g_00000001415F6C40, 0);
    sub_000000014028F7C0(pUnit, true);
    if (pUnit->type == 0)
        sub_00000001403640F0(pUnit->game, pUnit);
}
