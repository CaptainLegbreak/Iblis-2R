#include "D2Assert.h"

struct D2GameStrc;

struct sub_00000001403B1650_Target
{
    char unk0x00[0x30];
    int nId;                                // 0x30
};

struct sub_00000001403B1650_Link
{
    char unk0x00[0x18];
    sub_00000001403B1650_Target* pTarget;   // 0x18
};

struct sub_00000001403B1650_Unit
{
    char unk0x000[0x100];
    sub_00000001403B1650_Link* pLink;       // 0x100
};

void sub_00000001403632B0(D2GameStrc* pGame, sub_00000001403B1650_Unit* pUnit, int nId, int nFlag);   // 0x00000001403632B0

// 0x00000001403B1650
int sub_00000001403B1650(D2GameStrc* pGame, sub_00000001403B1650_Unit* pUnit)
{
    D2_ASSERT(pUnit);
    if (pUnit->pLink && pUnit->pLink->pTarget)
    {
        sub_00000001403632B0(pGame, pUnit, pUnit->pLink->pTarget->nId, 1);
        return 1;
    }
    return 0;
}
