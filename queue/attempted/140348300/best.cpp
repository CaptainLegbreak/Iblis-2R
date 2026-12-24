#include "D2Assert.h"
struct D2GameStrc;struct StatList;
struct D2UnitStrc{int type;char gap4[8];int mode;char gap10[0xC8];D2GameStrc*game;char gapE0[0x44];unsigned flags,flagsEx;};
struct Unit;
void sub_000000014037DFF0(void*,Unit*,int,int); // 0x14037DFF0
void sub_00000001402554A0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x00000001402554A0
struct Unit_140185C60;
int sub_0000000140255B30(Unit_140185C60*,int); // 0x140255B30
void Animation(D2UnitStrc*,const char*,int); // 0x140238EB0
void sub_00000001402487B0(D2UnitStrc*,bool); // 0x1402487B0
// iblis: differs this caller sets only dl
void sub_0000000140318D70(D2GameStrc*,D2UnitStrc*); // 0x140318D70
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
struct StatNode_140348300
{
    char unk0x00[0x20];
    int nState;                             // 0x20
    char unk0x24[0x68 - 0x24];
    StatNode_140348300* pNext;              // 0x68
};
struct StatRoot_140348300
{
    char unk0x00[0x1C];
    int nFlags;                             // 0x1C, negative for a root list
    char unk0x20[0xD0 - 0x20];
    StatNode_140348300* pFirst;             // 0xD0
};
bool sub_0000000140393590(unsigned char nVersion, D2UnitStrc* pUnit, int nState, StatList* pList);   // 0x0000000140393590
// iblis: differs the third argument is the state's number, which this function does not read

inline int CountState_140348300(D2UnitStrc* pUnit, int nState)
{
    StatRoot_140348300* pRoot = *(StatRoot_140348300**)((char*)pUnit + 0x88);
    if (!pRoot || pRoot->nFlags >= 0)
        return -1;
    int nCount = 0;
    for (StatNode_140348300* p = pRoot->pFirst; p; p = p->pNext)
    {
        if (p->nState == nState)
            ++nCount;
    }
    return nCount;
}

// Removes the state's list, then, once no other list carries the state, clears it and refreshes the unit's passives.
// 0x0000000140348300
void sub_0000000140348300(unsigned char nVersion, D2UnitStrc* pUnit, int nState, StatList* pList)
{
    sub_0000000140393590(nVersion, pUnit, nState, pList);
    D2_ASSERT(pUnit);
    sub_000000014037DFF0(nullptr, reinterpret_cast<Unit*>(pUnit), 1, nState);
    if (Dead(pUnit) && sub_0000000140255B30(reinterpret_cast<Unit_140185C60*>(pUnit), nState))
        return;
    if (CountState_140348300(pUnit, nState) != 0)
        return;
    sub_00000001402554A0((D2UnitStrc*)pUnit, nState, 0);
    Animation(pUnit, "", 0);
    sub_00000001402487B0(pUnit, true);
    if (pUnit->type == 0)
        sub_0000000140318D70(pUnit->game, pUnit);
}
