// 0x000000014058A050  Source/D2Game/Items/ItemsMagic.cpp
// Based on Iblis-Codex ITEMS_AssignStaffModsForFormat (Source/D2Game/ITEMS/ItemsMagic.cpp): gives a class staff its
// skill mods (the class's skills from its first, through the format's routine). D2R counts eight classes, looks the
// class skills up by the item's data set, asserts the class has skills and passes the count on.
#include "D2Assert.h"

struct D2GameStrc;
struct D2UnitStrc;

struct D2ItemDropStrc
{
    char _unk0x00[0x10];
    D2GameStrc* pGame;                               // +0x10
    int nItemLvl;                                    // +0x18
    char _unk0x1C[0xA4];
    unsigned int dwFlags2;                           // +0xC0
};

int ITEMS_GetStaffMods(D2UnitStrc* pItem);   // 0x0000000140372B80
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
int sub_000000014033CB30(unsigned char nDataSet, int nClassId);   // 0x000000014033CB30
int SKILLS_GetClassSkillId(unsigned char nDataSet, int nClassId, int nPosition);   // 0x000000014033DDE0
unsigned short ITEMS_GetItemFormat(D2UnitStrc* pItem);   // 0x00000001403730D0
void sub_000000014058B7C0(D2UnitStrc* pItem, int nItemLevel, int nClassFirstSkillId, int nSkillCount);   // 0x000000014058B7C0
void sub_000000014058AF50(D2GameStrc* pGame, D2UnitStrc* pItem, int nItemLvl, int nClassFirstSkillId, int nSkillCount, int nItemDropLvl);   // 0x000000014058AF50

// 0x000000014058A050
void ITEMS_AssignStaffModsForFormat(D2UnitStrc* pItem, D2ItemDropStrc* pItemDrop)
{
    const int nClassId = ITEMS_GetStaffMods(pItem);
    const unsigned char nDataSet = UNITS_GetDataSet(pItem);
    if (nClassId < 0 || nClassId >= 8)
    {
        return;
    }

    const int nSkillCount = sub_000000014033CB30(nDataSet, nClassId);
    if (nSkillCount <= 0)
    {
#line 332 "D2Game\\src\\Items\\ItemsMagic.cpp"
        D2_ASSERT(nSkillCount > 0);
        return;
    }

    const int nSkillId = SKILLS_GetClassSkillId(nDataSet, nClassId, 0);
    const int nItemLevel = pItemDrop->nItemLvl;
    if (!ITEMS_GetItemFormat(pItem))
    {
        sub_000000014058B7C0(pItem, nItemLevel, nSkillId, nSkillCount);
    }
    else
    {
        sub_000000014058AF50(pItemDrop->pGame, pItem, nItemLevel, nSkillId, nSkillCount, pItemDrop->dwFlags2 & 0x20 ? pItemDrop->nItemLvl : 0);
    }
}
