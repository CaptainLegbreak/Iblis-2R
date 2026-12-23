// 0x00000001404482D0
// Adapted from Iblis-Codex SKILLS_SrvDo035_FistsOfFire_ClawsOfThunder_BladesOfIce (1.14d 0x005D35D0).
#include "D2Assert.h"

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char version;                  // 0x106
};
struct D2InventoryStrc;
struct D2ItemDataStrc
{
    char unk0x00[0x18];
    unsigned int dwFlags;                   // 0x18
};
struct D2SkillStrc
{
    char unk0x00[0x24];
    int nFrame;                             // 0x24
};
struct D2SkillListStrc
{
    char unk0x00[0x18];
    D2SkillStrc* pUsedSkill;                // 0x18
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x0C];
    D2ItemDataStrc* pItemData;              // 0x10
    char unk0x18[0xE8];
    D2SkillListStrc* pSkills;               // 0x100
    char unk0x108[0x1C];
    unsigned int dwFlags;                   // 0x124
};
struct Grid
{
    char unk0x00[0x18];
    D2UnitStrc** slots;                     // 0x18
};
struct Info
{
    unsigned char width;
    unsigned char height;
};
struct D2InventoryStrc
{
    unsigned int signature;                 // 0x00
};

extern Info g_0000000141995918;   // 0x0000000141995918
D2InventoryStrc* sub_000000014027D6D0(D2UnitStrc* pUnit);   // 0x000000014027D6D0
Grid* INVENTORY_GetGrid(D2InventoryStrc* pInventory, unsigned long long index, const Info* pInfo);   // 0x0000000140285100
int IsA(D2UnitStrc* pUnit, int nType);   // 0x0000000140273980
int SKILLS_SrvDo034_TigerStrike_CobraStrike_RoyalStrike(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x0000000140447F90

inline D2UnitStrc* GetLeftHandItem(D2InventoryStrc* pInventory)
{
    if (!pInventory)
        return 0;
    if (pInventory->signature != 0x1020304)
        return nullptr;
    Grid* pGrid = INVENTORY_GetGrid(pInventory, 0, (const Info*)&g_0000000141995918);
    if (!pGrid)
        return nullptr;
    return pGrid->slots[4];
}

inline D2UnitStrc* GetRightHandItem(D2InventoryStrc* pInventory)
{
    if (pInventory && pInventory->signature == 0x1020304)
    {
        Grid* pGrid = INVENTORY_GetGrid(pInventory, 0, (const Info*)&g_0000000141995918);
        if (pGrid)
            return pGrid->slots[5];
    }
    return nullptr;
}

inline bool ItemBlocked(D2UnitStrc* pItem)
{
    if (pItem->dwUnitType == 4 && pItem->pItemData)
    {
        if (pItem->pItemData->dwFlags & 0x100)
            return true;
        if (pItem->pItemData->dwFlags & 0x4000)
            return true;
    }
    return false;
}

// 0x00000001404482D0
int sub_00000001404482D0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    D2_ASSERT(pUnit);

    D2SkillListStrc* pSkills = pUnit->pSkills;
    if (!pSkills)
        return 0;
    D2SkillStrc* pUsedSkill = pSkills->pUsedSkill;
    if (!pUsedSkill)
        return 0;
    const int nFrame = pUsedSkill->nFrame;
    const bool bClearFlag = (nFrame & 1) == 0;
    pUsedSkill->nFrame = nFrame + 1;

    D2InventoryStrc* pInventory = sub_000000014027D6D0(pUnit);
    if (pInventory)
    {
        D2UnitStrc* pRight = GetLeftHandItem(pInventory);
        D2UnitStrc* pLeft = GetRightHandItem(pInventory);
        if (pRight == pLeft || !pRight || !pLeft || ItemBlocked(pRight) || ItemBlocked(pLeft)
            || !IsA(pRight, 45) || !IsA(pLeft, 45))
        {
            pUnit->dwFlags |= 0x40;
            goto call_skill;
        }
    }

    if (bClearFlag)
        pUnit->dwFlags &= ~0x40;
    else
        pUnit->dwFlags |= 0x40;

call_skill:
    SKILLS_SrvDo034_TigerStrike_CobraStrike_RoyalStrike(pGame, pUnit, nSkillId, nSkillLevel);
    return 1;
}
