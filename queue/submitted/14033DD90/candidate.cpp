// Iblis-Codex PLRMSG_SelectDualWieldSkill (1.14d 0x00549960, Source/D2Game/PLAYER/PlrMsg.cpp), made x64.
// D2R toggles the skill's parameter before the dual-wield test.
// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

struct D2SkillsTxt
{
    short nSkillId;                         // 0x00
};
struct D2SkillStrc
{
    D2SkillsTxt* pSkillsTxt;                // 0x00
    D2SkillStrc* pNextSkill;                // 0x08
    char pad10[0x20];
    int nTargetGUID;                            // 0x30
    char pad34[0x10];
    int nOwnerGUID;                         // 0x44
};
struct D2SkillListStrc
{
    D2SkillStrc* pFirstSkill;               // 0x00
};
struct D2ItemDataStrc
{
    char pad00[0x18];
    unsigned int dwItemFlags;               // 0x18
};
struct D2UnitStrc
{
    int type;                               // 0x00
    unsigned classId;                       // 0x04
    char pad08[0x8];
    D2ItemDataStrc* pItemData;              // 0x10
    char pad18[0xE8];
    D2SkillListStrc* pSkills;               // 0x100
    char pad108[0xB5];
    unsigned char tableIndex;               // 0x1BD
};
struct Inventory
{
    unsigned int signature;
};
struct Grid
{
    unsigned char reserved[24];
    D2UnitStrc** slots;
};
struct Info;
struct GridInfo;
struct Record_14025BCE0
{
    char pad00[0x12E];
    unsigned short wType;                   // 0x12E
};

extern GridInfo g_GridInfo; // 0x0000000141995918
Record_14025BCE0* sub_000000014025BCE0(unsigned char nVersion, unsigned int nIndex);   // 0x000000014025BCE0
int IsA(D2UnitStrc* pItem, int nItemType);   // 0x0000000140273980
// iblis: differs the same object under the type this unit uses
void* GetPlayerData(D2UnitStrc*); // 0x000000014027D6D0
Grid* INVENTORY_GetGrid(Inventory* inventory, size_t index, const Info* info); // 0x0000000140285100

// Inventory.cpp, inlined by LTCG
inline D2UnitStrc* INVENTORY_GetItemFromBodyLoc(Inventory* pInventory, int nBodyLoc)
{
    if (!pInventory)
        return nullptr;
    if (pInventory->signature != 0x01020304)
        return nullptr;
    Grid* pGrid = INVENTORY_GetGrid(pInventory, 0, reinterpret_cast<const Info*>(&g_GridInfo));
    if (!pGrid)
        return nullptr;
    D2UnitStrc* const pItem = pGrid->slots[nBodyLoc];
    if (!pItem)
        return nullptr;
    return pItem;
}

// Items.cpp, inlined by LTCG
inline D2ItemDataStrc* ITEMS_GetItemData(D2UnitStrc* pItem)
{
    if (pItem && pItem->type == 4)
        return pItem->pItemData;
    return nullptr;
}
inline int ITEMS_CheckItemFlag(D2UnitStrc* pItem, unsigned int dwFlag)
{
    if (pItem->type == 4 && pItem->pItemData)
        return pItem->pItemData->dwItemFlags & dwFlag;
    return 0;
}

// Items.cpp, inlined by LTCG
inline int ITEMS_GetItemType(D2UnitStrc* pItem)
{
    if (pItem && pItem->type == 4)
    {
        Record_14025BCE0* pRecord = sub_000000014025BCE0(pItem->tableIndex, pItem->classId);
        if (pRecord)
            return pRecord->wType;
    }
    return 0;
}

// Items.cpp, inlined by LTCG
inline int ITEMS_CanBeEquipped(D2UnitStrc* pItem)
{
    return !ITEMS_CheckItemFlag(pItem, 0x100) && !ITEMS_CheckItemFlag(pItem, 0x4000);
}

// Skills.cpp, inlined by LTCG
inline D2SkillStrc* SKILLS_GetSkillById(D2UnitStrc* pUnit, int nSkillId, int nOwnerGUID)
{
    D2_ASSERT(pUnit);
    if (!pUnit->pSkills)
        return nullptr;
    D2SkillStrc* pSkill = pUnit->pSkills->pFirstSkill;
    while (pSkill)
    {
        if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->nOwnerGUID == nOwnerGUID)
            break;
        pSkill = pSkill->pNextSkill;
        if (!pSkill)
        {
            // non-original: a loop that does nothing; it keeps the list's end apart from the skill found
            for (int nOnce = 1; nOnce; --nOnce)
            {
            }
            return nullptr;
        }
    }
    return pSkill;
}

// 0x000000014033DD90
D2SkillStrc* PLRMSG_SelectDualWieldSkill(D2UnitStrc* pUnit, D2SkillStrc* pSkill)
{
    D2SkillStrc* pUsedSkill = pSkill;
    if (!pSkill || !pSkill->pSkillsTxt->nSkillId)
    {
        Inventory* pInventory = static_cast<Inventory*>(GetPlayerData(pUnit));
        D2UnitStrc* pRightWeapon = INVENTORY_GetItemFromBodyLoc(pInventory, 4);
        if (pRightWeapon && (!ITEMS_CanBeEquipped(pRightWeapon) || ITEMS_GetItemType(pRightWeapon) == 38))
            pRightWeapon = nullptr;

        D2UnitStrc* pLeftWeapon = INVENTORY_GetItemFromBodyLoc(pInventory, 5);
        if (pLeftWeapon && (!ITEMS_CanBeEquipped(pLeftWeapon) || ITEMS_GetItemType(pLeftWeapon) == 38))
            pLeftWeapon = nullptr;

        pSkill->nTargetGUID = pSkill->nTargetGUID ? 0 : 5;

        if (pRightWeapon && pLeftWeapon && IsA(pRightWeapon, 45) && IsA(pLeftWeapon, 45) && pSkill->nTargetGUID == 5)
        {
            pUsedSkill = SKILLS_GetSkillById(pUnit, 5, -1);
            D2_ASSERT(pUsedSkill);
        }
    }

    return pUsedSkill;
}
