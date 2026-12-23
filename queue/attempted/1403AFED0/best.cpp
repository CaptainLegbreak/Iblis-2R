#include "D2Assert.h"

struct D2UnitStrc;
struct Slots_1403AFED0
{
    char p00[0x20];
    D2UnitStrc* pRightArm;                  // 0x20
    D2UnitStrc* pLeftArm;                   // 0x28
};
struct Grid
{
    char p00[0x18];
    Slots_1403AFED0* slots;                 // 0x18
};
struct Inventory
{
    unsigned int signature;                 // 0x00
};
struct GridInfo;
extern GridInfo g_GridInfo;   // 0x0000000141995918
struct Info;
struct D2SkillsTxt
{
    short nSkillId;                         // 0x00
};
struct D2SkillStrc
{
    D2SkillsTxt* pSkillsTxt;                // 0x00
};
struct D2SkillListStrc
{
    char p00[0x18];
    D2SkillStrc* pUsedSkill;                // 0x18
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char p008[0xF8];
    D2SkillListStrc* pSkills;               // 0x100
    char p108[0xB5];
    unsigned char tableIndex;               // 0x1BD
};
struct Record_14025BCE0
{
    char p000[0x12E];
    short nItemType;                        // 0x12E
    char p130[0x12];
    unsigned char bFlag142;                 // 0x142
};
struct ItemTypeRecord
{
    char p00[0x10];
    unsigned char field_10;                 // 0x10
};
D2UnitStrc* Weapon(D2UnitStrc* pUnit);   // 0x00000001402826C0
int sub_000000014026E2F0(D2UnitStrc* pItem);   // 0x000000014026E2F0
int STATLIST_UnitGetItemStatOrSkillStatValue(D2UnitStrc* pUnit, int nStat, unsigned short nLayer);   // 0x0000000140254600
Inventory* sub_000000014027D6D0(D2UnitStrc* pUnit);   // 0x000000014027D6D0
Grid* INVENTORY_GetGrid(Inventory* pInventory, unsigned long long nIndex, const Info* pInfo);   // 0x0000000140285100
Record_14025BCE0* sub_000000014025BCE0(unsigned char nVersion, unsigned int nIndex);   // 0x000000014025BCE0
ItemTypeRecord* sub_000000014026DAD0(unsigned char nVersion, int nId);   // 0x000000014026DAD0
int sub_0000000140275780(D2UnitStrc* pItem);   // 0x0000000140275780

inline D2SkillStrc* GetUsedSkill(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->pSkills ? pUnit->pSkills->pUsedSkill : nullptr;
}

inline D2UnitStrc* GetHandItem(Inventory* pInventory, bool bLeft)
{
    if (pInventory->signature != 0x1020304)
        return nullptr;
    Grid* pGrid = INVENTORY_GetGrid(pInventory, 0, (const Info*)&g_GridInfo);
    if (!pGrid)
        return nullptr;
    return bLeft ? pGrid->slots->pLeftArm : pGrid->slots->pRightArm;
}

inline int IsStackable(D2UnitStrc* pItem)
{
    if (!pItem || pItem->dwUnitType != 4)
        return 0;
    Record_14025BCE0* pItemsTxt = sub_000000014025BCE0(pItem->tableIndex, pItem->dwClassId);
    D2_ASSERT(pItemsTxt);
    return pItemsTxt->bFlag142;
}

// The body of 0x000000014026FA00.
inline int IsThrowableType(D2UnitStrc* pItem)
{
    if (!pItem || pItem->dwUnitType != 4)
        return 0;
    Record_14025BCE0* pItemsTxt = sub_000000014025BCE0(pItem->tableIndex, pItem->dwClassId);
    int nType = -1;
    if (pItemsTxt)
        nType = pItemsTxt->nItemType;
    ItemTypeRecord* pItemType = sub_000000014026DAD0(pItem->tableIndex, nType);
    return pItemType ? pItemType->field_10 : 0;
}

__forceinline bool IsAmmo(D2UnitStrc* pItem)
{
    return IsStackable(pItem) || IsThrowableType(pItem) || STATLIST_UnitGetItemStatOrSkillStatValue(pItem, 125, 0);
}

// SKILLS_CanUseWeaponAmmo (1.14d 0x0056C4E0, body from Iblis-Codex): whether the player's weapon still has what it shoots or throws.
// 0x00000001403AFED0
int sub_00000001403AFED0(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    if (pUnit->dwUnitType != 0)
        return 1;
    D2UnitStrc* pWeapon = Weapon(pUnit);
    if (!pWeapon)
        return 0;
    D2SkillStrc* pSkill = GetUsedSkill(pUnit);
    if (!pSkill)
        return 0;
    int bNoAmmoItem = 1;
    if (sub_000000014026E2F0(pWeapon))
    {
        bNoAmmoItem = 0;
        if (pSkill->pSkillsTxt->nSkillId == 0 && STATLIST_UnitGetItemStatOrSkillStatValue(pWeapon, 157, 0))
            return 1;
    }
    Inventory* pInventory = sub_000000014027D6D0(pUnit);
    if (!pInventory)
        return 0;
    D2UnitStrc* pRightArm = GetHandItem(pInventory, false);
    if (pRightArm && (!bNoAmmoItem || pRightArm == pWeapon) && IsAmmo(pRightArm))
        return sub_0000000140275780(pRightArm);
    D2UnitStrc* pLeftArm = GetHandItem(pInventory, true);
    if (pLeftArm && (!bNoAmmoItem || pLeftArm == pWeapon) && IsAmmo(pLeftArm))
        return sub_0000000140275780(pLeftArm);
    return 0;
}
