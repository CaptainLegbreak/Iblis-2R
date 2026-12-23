// Iblis-Codex: SKILLS_IsItemAllowedForSkill (Source/D2Common/SKILLS/Skills.cpp).
#include <stdint.h>

struct Record_14025BCE0
{
    char aPad00[0x12E];
    short wType;                            // 0x12E
};
struct ItemTypeRecord
{
    char aPad00[0xC];
    short field_0C;                         // 0x0C
};
struct StatRecord;
struct StatList;
struct D2UnitStrc;
struct ItemData
{
    char aPad00[0x18];
    unsigned int flags;                     // 0x18
};
struct Unit
{
    int type;                               // 0x000
    int classId;                            // 0x004
    char aPad008[8];
    ItemData* pItemData;                    // 0x010
    char aPad018[0x70];
    StatList* stats;                        // 0x088
    char aPad090[0x12D];
    unsigned char tableIndex;               // 0x1BD
};
struct SkillRecord
{
    short id;                               // 0x00
    char aPad02[0x24];
    unsigned char nFlags26;                 // 0x26
    char aPad27[0x11];
    short nIType[2][3];                     // 0x38
    short nEType[2][2];                     // 0x44
};

int IsA(void* pItem, int nType);   // 0x0000000140273980
Record_14025BCE0* sub_000000014025BCE0(uint8_t nVersion, uint32_t nIndex);   // 0x000000014025BCE0
ItemTypeRecord* sub_000000014026DAD0(uint8_t nVersion, int nId);   // 0x000000014026DAD0
int STATLIST_UnitGetItemStatOrSkillStatValue(D2UnitStrc* unit, int stat, unsigned short layer);   // 0x0000000140254600
int sub_000000014026E2F0(Unit* item);   // 0x000000014026E2F0
int sub_00000001402726B0(Unit* item);   // 0x00000001402726B0
StatRecord* sub_00000001400F94C0(uint8_t nVersion, int nId);   // 0x00000001400F94C0
int sub_0000000140250F10(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250F10

// The item type a weapon's ammunition has: the body verified for 0x14026E2F0.
__forceinline int ITEMS_GetAmmoType(Unit* pItem)
{
    if (!pItem || pItem->type != 4)
        return 0;
    Record_14025BCE0* const pRecord = sub_000000014025BCE0(pItem->tableIndex, pItem->classId);
    int nType = -1;
    if (pRecord)
        nType = pRecord->wType;
    ItemTypeRecord* const pType = sub_000000014026DAD0(pItem->tableIndex, nType);
    return pType ? pType->field_0C : 0;
}
__forceinline ItemData* UNITS_GetItemData(Unit* pUnit)
{
    return pUnit->type == 4 ? pUnit->pItemData : nullptr;
}
__forceinline int ITEMS_CheckItemFlag(Unit* pItem, unsigned int dwFlag)
{
    if (pItem->type == 4 && pItem->pItemData)
        return (pItem->pItemData->flags & dwFlag);
    return 0;
}
__forceinline int STATLIST_UnitGetStatValue(Unit* pUnit, int nStat)
{
    StatList* const pStats = pUnit->stats;
    if (!pStats)
        return 0;
    StatRecord* const pRecord = sub_00000001400F94C0(pUnit->tableIndex, nStat);
    if (!pRecord)
        return 0;
    return sub_0000000140250F10(pStats, nStat << 16, pRecord);
}
inline D2UnitStrc* Cast(Unit* pUnit) { return reinterpret_cast<D2UnitStrc*>(pUnit); }

// Whether an item (or the empty hand) goes with one of a skill's two lists of item types; ammunition has to fit the other hand's weapon.
// 0x0000000140290690
int sub_0000000140290690(Unit* pItem, Unit* pUnit, SkillRecord* pSkill, int nType)
{
    if (!pItem)
    {
        if (pSkill->nEType[nType][0] <= 0 && pSkill->nIType[nType][0] <= 0)
            return 1;
        if ((pSkill->nIType[0][0] == 0x2D || pSkill->nIType[0][0] == 0x2E || pSkill->nIType[0][0] == 0x44)
            && pSkill->nIType[1][0] <= 0 && !IsA(nullptr, 0x2D) && !IsA(pUnit, 0x2D))
            return 1;
        if (pSkill->nIType[0][0] == 0x44 && pSkill->nIType[1][0] <= 0 && !IsA(nullptr, 0x2D) && !IsA(pUnit, 0x2D))
            return 1;
        return 0;
    }

    int i = 0;
    short* pEType = pSkill->nEType[nType];
    for (; i < 2; ++i, ++pEType)
    {
        if (*pEType <= 0)
            break;
        if (IsA(pItem, *pEType))
            return 0;
    }
    i = 0;
    short (*const pLists)[3] = pSkill->nIType;
    short* pIType = pLists[nType];
    for (; i < 3; ++i, ++pIType)
    {
        if (*pIType <= 0)
            return i == 0;
        if (IsA(pItem, *pIType))
        {
            if (ITEMS_CheckItemFlag(pItem, 0x4000) || ITEMS_CheckItemFlag(pItem, 0x100))
                {
                if (pSkill->id)
                    return 0;
                return 1;
            }
            if (ITEMS_GetAmmoType(pItem))
            {
                if (pSkill->nFlags26 & 1)
                    return 1;
                if (!pSkill->id && STATLIST_UnitGetItemStatOrSkillStatValue(Cast(pItem), 0x9D, 0))
                    return 1;
                if (!pUnit || !IsA(pUnit, sub_000000014026E2F0(pItem)))
                    return 0;
                if (!pSkill->id && STATLIST_UnitGetItemStatOrSkillStatValue(Cast(pUnit), 0x9D, 0))
                    return 1;
                if (!sub_00000001402726B0(pUnit))
                    return 1;
                if (STATLIST_UnitGetStatValue(pUnit, 0x46) <= 0)
                    return 0;
            }
            return 1;
        }
    }
    return 0;
}
