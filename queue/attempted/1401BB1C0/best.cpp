#include "D2Assert.h"

// SKILLS_SwapDualWieldSkill (1.14d 0x004C6DE0 in Source/D2Client/SKILLS/Skills.cpp, body from Iblis-Codex), D2R form:
// it returns the skill to use (the attack or left-hand swing) when both hands hold a weapon, else the used skill.

struct D2ItemDataStrc
{
    char _unk0x00[0x18];
    unsigned int dwItemFlags;               // 0x18
};
struct Record_1401B7560
{
    short id;                               // 0x00
};
struct Skill
{
    Record_1401B7560* record;               // 0x00
    Skill* next;                            // 0x08
    char pad10[0x20];
    int nParam4;                            // 0x30
    char pad34[0x10];
    int owner;                              // 0x44
};
struct Skills
{
    Skill* first;                           // 0x00
    char pad08[0x10];
    Skill* pUsedSkill;                      // 0x18
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char _unk0x08[0x8];
    D2ItemDataStrc* pItemData;              // 0x010
    char _unk0x18[0xE8];
    Skills* skills;                         // 0x100
    char _unk0x108[0xB5];
    unsigned char tableIndex;               // 0x1BD
};
struct Record_14025BCE0
{
    char _unk0x000[0x12E];
    short wType;                            // 0x12E
};
struct BodySlots_1401BB1C0
{
    D2UnitStrc* apItems[13];                // 0x00
};
struct Grid_1401BB1C0
{
    char p00[0x18];
    BodySlots_1401BB1C0* pSlots;            // 0x18
};
struct Inventory_1401BB1C0
{
    unsigned int dwSignature;               // 0x00
};
struct GridInfo;
extern GridInfo g_GridInfo;   // 0x0000000141995918
struct Info;

// iblis: differs the same object under the type name this unit uses
Inventory_1401BB1C0* sub_000000014027D6D0(D2UnitStrc* pUnit);   // 0x000000014027D6D0
Grid_1401BB1C0* INVENTORY_GetGrid(Inventory_1401BB1C0* pInventory, size_t nIndex, const Info* pInfo);   // 0x0000000140285100
// iblis: differs the same object under the type name this unit uses
Record_14025BCE0* sub_000000014025BCE0(unsigned char nVersion, unsigned int nIndex);   // 0x000000014025BCE0
int IsA(D2UnitStrc* pItem, int nType);   // 0x0000000140273980
// iblis: differs the same object under the type name this unit uses

inline D2UnitStrc* INVENTORY_GetItemFromBodyLoc(Inventory_1401BB1C0* pInventory, int nBodyLoc)
{
    if (!pInventory)
        return nullptr;
    if (pInventory->dwSignature == 0x1020304)
    {
        Grid_1401BB1C0* pGrid = INVENTORY_GetGrid(pInventory, 0, (const Info*)&g_GridInfo);
        if (pGrid)
            return pGrid->pSlots->apItems[nBodyLoc];
    }
    return nullptr;
}

inline int ITEMS_CheckItemFlag(D2UnitStrc* pItem, unsigned int nFlag)
{
    if (pItem->dwUnitType != 4 || !pItem->pItemData)
        return 0;
    return pItem->pItemData->dwItemFlags & nFlag;
}

inline int ITEMS_CanBeEquipped(D2UnitStrc* pItem)
{
    if (ITEMS_CheckItemFlag(pItem, 0x100) || ITEMS_CheckItemFlag(pItem, 0x4000))
        return 0;
    return 1;
}

inline int ITEMS_GetItemType(D2UnitStrc* pItem)
{
    if (pItem && pItem->dwUnitType == 4)
    {
        Record_14025BCE0* pRecord = sub_000000014025BCE0(pItem->tableIndex, pItem->dwClassId);
        if (pRecord)
            return pRecord->wType;
    }
    return 0;
}

inline Skill* SKILLS_GetSkillById(D2UnitStrc* pUnit, int nSkillId, int nOwner)
{
    if (!pUnit->skills)
        return nullptr;
    Skill* pSkill = pUnit->skills->first;
    while (pSkill)
    {
        if (pSkill->record->id == nSkillId && (unsigned int)pSkill->owner == nOwner)
            break;
        pSkill = pSkill->next;
    }
    if (!pSkill)
        return nullptr;
    return pSkill;
}
inline Skill* SKILLS_GetSkillById2(D2UnitStrc* pUnit, int nSkillId, int nOwner)
{
    if (!pUnit->skills)
        return nullptr;
    Skill* pSkill = pUnit->skills->first;
    while (pSkill)
    {
        if (pSkill->record->id == nSkillId && (unsigned int)pSkill->owner == nOwner)
            break;
        pSkill = pSkill->next;
    }
    return pSkill;
}

// 0x00000001401BB1C0
Skill* sub_00000001401BB1C0(D2UnitStrc* pUnit, int nSkillId)
{
    D2_ASSERT(pUnit);
    Skill* pResult;
    if (!pUnit->skills)
        pResult = nullptr;
    else
        pResult = pUnit->skills->pUsedSkill;
    if (nSkillId != 0)
        return pResult;

    Inventory_1401BB1C0* pInventory = sub_000000014027D6D0(pUnit);
    D2UnitStrc* pRightHand = INVENTORY_GetItemFromBodyLoc(pInventory, 4);
    if (pRightHand && (!ITEMS_CanBeEquipped(pRightHand) || ITEMS_GetItemType(pRightHand) == 38))
        pRightHand = nullptr;

    D2UnitStrc* pLeftHand = INVENTORY_GetItemFromBodyLoc(pInventory, 5);
    if (pLeftHand && (!ITEMS_CanBeEquipped(pLeftHand) || ITEMS_GetItemType(pLeftHand) == 38))
        pLeftHand = nullptr;

    Skill* pSkill = SKILLS_GetSkillById(pUnit, 0, -1);
    if (!pSkill->nParam4)
    {
        pSkill->nParam4 = 5;
        pSkill = SKILLS_GetSkillById2(pUnit, 5, -1);
    }
    else
    {
        pSkill->nParam4 = 0;
    }

    if (IsA(pRightHand, 45) && IsA(pLeftHand, 45))
        pResult = pSkill;
    return pResult;
}
