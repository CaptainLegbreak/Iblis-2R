#include "D2Assert.h"

struct D2GameStrc;

struct sub_0000000140365920_Target
{
    char unk0x00[0x30];
    int nId;                                // 0x30
};

struct sub_0000000140365920_Link
{
    char unk0x00[0x18];
    sub_0000000140365920_Target* pTarget;   // 0x18
};

struct D2UnitStrc
{
    char unk0x000[0x100];
    sub_0000000140365920_Link* pLink;       // 0x100
};

void sub_0000000140317ED0(D2GameStrc*g,D2UnitStrc*u,int id,int kill);   // 0x0000000140317ED0

// 0x0000000140365920
int sub_0000000140365920(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    if (pUnit->pLink && pUnit->pLink->pTarget)
    {
        sub_0000000140317ED0(pGame, pUnit, pUnit->pLink->pTarget->nId, 1);
        return 1;
    }
    return 0;
}
