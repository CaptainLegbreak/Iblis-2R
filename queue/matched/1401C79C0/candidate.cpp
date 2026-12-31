// SKILLDESC_DrawShieldDamageLine
// The damage of a shield skill (Smite): the shield's own damage, Holy Shield's when it is on, and the unit's bonuses. Follows
// the Debug build's 0x140855D80.
#include <cstring>
#include "D2Assert.h"

struct D2SkillStrc;
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
struct StatRecord;
struct D2StatListStrc
{
    char unk0x00[0x1C];
    int dwFlags;                            // 0x1C
    char unk0x20[0xAF0 - 0x20];
    unsigned int aStates[8];                // 0xAF0
};
struct D2ItemDataStrc
{
    char unk0x00[0x18];
    int dwItemFlags;                        // 0x18
};
struct D2SkillStrc
{
    struct SkillsTxtId
    {
        short nSkillId;                     // 0x00
    }* pSkillsTxt;                          // 0x00
    D2SkillStrc* pNextSkill;                // 0x08
    char unk0x10[0x40 - 0x10];
    int nSkillLevel;                        // 0x40
    char unk0x44[0x4C - 0x44];
    int nOwnerGUID;                         // 0x4C
};
struct D2SkillListStrc
{
    D2SkillStrc* pFirstSkill;               // 0x00
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char unk0x08[0x10 - 0x08];
    D2ItemDataStrc* pItemData;              // 0x10
    char unk0x18[0x88 - 0x18];
    D2StatListStrc* stats;            // 0x88
    char unk0x90[0x100 - 0x90];
    D2SkillListStrc* pSkills;               // 0x100
    char unk0x108[0x1BD - 0x108];
    unsigned char nVersion;                 // 0x1BD
};
struct D2DataTablesStrc
{
    char unk0x000[0x298];
    int nStatesTxtRecordCount;              // 0x298
    char unk0x29C[0x308 - 0x29C];
    unsigned int* pDamBlueMask;             // 0x308
    unsigned int* pDamRedMask;              // 0x310
    char unk0x318[0x14E0 - 0x318];
    int* pLimit_1500;                       // 0x14E0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
struct StatList;
StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nId);   // 0x00000001400DD5D0
int sub_000000014020BB70(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB70
struct Record_140214DE0
{
    char unk0x00[0x102];
    short nMissileType;                     // 0x102
    char unk0x104[0x10F - 0x104];
    unsigned char nMinDam;                  // 0x10F
    unsigned char nMaxDam;                  // 0x110
    char unk0x111[0x116 - 0x111];
    short nStrBonus;                        // 0x116
    short nDexBonus;                        // 0x118
};
Record_140214DE0* sub_0000000140214DE0(unsigned char nVersion, unsigned int nIndex);   // 0x0000000140214DE0
struct UNIT;
struct Unit;
struct Inventory;
void* sub_0000000140236970(Unit* pUnit);   // 0x0000000140236970
struct Grid_1401C79C0
{
    char unk0x00[0x18];
    D2UnitStrc** ppItems;                   // 0x18
};
struct GridInfo;
struct Grid;
struct Info;
extern GridInfo g_GridInfo;                 // 0x00000001418A6950
Grid* INVENTORY_GetGrid(Inventory* pInventory, unsigned long long nGrid, const Info* pInfo);   // 0x000000014023E110
int ITEMSIsA(UNIT* hItem, int nArg2);   // 0x000000014022CD00
struct SkillsTxt_1401C79C0
{
    short nSkillId;                         // 0x00
    char unk0x02[0x1C0 - 0x02];
    int dwDamage;                           // 0x1C0
    int dwLevelDamage;                      // 0x1C4
};
struct Record_1401B7560;
Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nSkillId);   // 0x0000000140067390
struct Game_14024AAB0;
struct Entry_14024AAB0;
int SKILLS_GetBonusSkillLevel(Game_14024AAB0* pUnit, Entry_14024AAB0* pSkill, int nArg3);   // 0x000000014024B130
int STATES_CheckStateMaskFlagsOnUnit(D2UnitStrc* pUnit, unsigned int* pMask);   // 0x0000000140255A00
// iblis: differs it returns 0 or 1, and only eax is tested here
int SKILLS_GetMinPhysDamage(unsigned char, D2UnitStrc*, int, int, int);   // 0x000000014024BF80
int SKILLS_GetMaxPhysDamage(unsigned char, D2UnitStrc*, int, int, int);   // 0x000000014024C1C0
void sub_00000001401C0B90(char* pBuffer, int nMin, int nMax);   // 0x00000001401C0B90

inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    D2StatListStrc* pStatList = pUnit->stats;
    if (!pStatList)
        return 0;
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->nVersion, nStat);
    if (!pRecord)
        return 0;
    return sub_000000014020BB70(reinterpret_cast<StatList*>(pStatList), nStat << 16 | nLayer, pRecord);
}

inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline int STATLIST_CheckState(D2StatListStrc* pStatList, int nState)
{
    if (!pStatList)
        return 0;
    if (pStatList->dwFlags >= 0)
        return 0;
    return pStatList->aStates[nState >> 5] & (1 << (nState & 31));
}

inline int STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    switch (UNITS_GetUnitType(pUnit))
    {
    case 0:
    case 1:
    case 3:
        if (nState >= DATATBLS_GetDataTables(pUnit->nVersion)->nStatesTxtRecordCount)
            return 0;
        return STATLIST_CheckState(pUnit->stats, nState);
    }
    return 0;
}

inline Record_140214DE0* ITEMS_GetItemsTxtRecord(D2UnitStrc* pItem)
{
    if (!pItem || pItem->dwUnitType != 4)
        return nullptr;
    return sub_0000000140214DE0(pItem->nVersion, pItem->dwClassId);
}

inline short ITEMS_GetStrengthBonus(D2UnitStrc* pItem)
{
    if (!pItem || pItem->dwUnitType != 4)
        return 100;
    Record_140214DE0* pItemsTxtRecord = sub_0000000140214DE0(pItem->nVersion, pItem->dwClassId);
    if (!pItemsTxtRecord)
        return 100;
    if (pItemsTxtRecord->nStrBonus == 1)
        return 100;
    return pItemsTxtRecord->nStrBonus;
}

inline short ITEMS_GetDexBonus(D2UnitStrc* pItem)
{
    if (!pItem || pItem->dwUnitType != 4)
        return 100;
    Record_140214DE0* pItemsTxtRecord = sub_0000000140214DE0(pItem->nVersion, pItem->dwClassId);
    if (!pItemsTxtRecord)
        return 100;
    if (pItemsTxtRecord->nDexBonus == 1)
        return 100;
    return pItemsTxtRecord->nDexBonus;
}

#define D2_MAX(a, b) ((a) > (b) ? (a) : (b))
#define D2_MIN(a, b) ((a) < (b) ? (a) : (b))

inline int ITEMS_CheckItemFlag(D2UnitStrc* pItem, int nFlag)
{
    if (!pItem || pItem->dwUnitType != 4)
        return 0;
    D2ItemDataStrc* pItemData = pItem->pItemData;
    if (!pItemData)
        return 0;
    return pItemData->dwItemFlags & nFlag;
}

inline int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwClassId;
}

inline int ITEMS_IsUsable(D2UnitStrc* pItem)
{
    if (!pItem)
        return 0;
    if (ITEMS_CheckItemFlag(pItem, 0x100) || ITEMS_CheckItemFlag(pItem, 0x4000))
        return 0;
    return 1;
}

inline D2UnitStrc* INVENTORY_GetItemFromBodyLoc(void* pInventory, int nBodyLoc)
{
    if (!pInventory || *static_cast<int*>(pInventory) != 0x1020304)
        return nullptr;
    Grid_1401C79C0* pGrid = reinterpret_cast<Grid_1401C79C0*>(INVENTORY_GetGrid(static_cast<Inventory*>(pInventory), 0, reinterpret_cast<const Info*>(&g_GridInfo)));
    if (!pGrid)
        return nullptr;
    return pGrid->ppItems[nBodyLoc];
}

inline int INVENTORY_GetEquippedShield(void* pInventory, D2UnitStrc** ppItem)
{
    if (!pInventory)
        return 0;
    if (ppItem)
        *ppItem = nullptr;
    D2UnitStrc* pLeft = INVENTORY_GetItemFromBodyLoc(pInventory, 4);
    if (ITEMS_IsUsable(pLeft) && ITEMSIsA(reinterpret_cast<UNIT*>(pLeft), 51))
    {
        if (ppItem)
            *ppItem = pLeft;
        return 1;
    }
    D2UnitStrc* pRight = INVENTORY_GetItemFromBodyLoc(pInventory, 5);
    if (ITEMS_IsUsable(pRight) && ITEMSIsA(reinterpret_cast<UNIT*>(pRight), 51))
    {
        if (ppItem)
            *ppItem = pRight;
        return 1;
    }
    return 0;
}

inline D2SkillListStrc* UNITS_GetSkills(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->pSkills;
}

inline D2SkillStrc* SKILLS_GetSkillById(D2UnitStrc* pUnit, int nSkillId, int nOwnerGUID)
{
    D2SkillListStrc* pSkills = UNITS_GetSkills(pUnit);
    if (!pSkills)
        return nullptr;
    for (D2SkillStrc* pSkill = pSkills->pFirstSkill; pSkill; pSkill = pSkill->pNextSkill)
    {
        if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->nOwnerGUID == nOwnerGUID)
            return pSkill;
    }
    return nullptr;
}

struct ExperienceRow
{
    int aMaxLevels[9];                      // 0x00
};
struct ExperienceTable
{
    ExperienceRow* pRows;                   // 0x00
    unsigned long long nRows;               // 0x08
    __forceinline ExperienceRow& operator[](unsigned long long n) { return pRows[n]; }
};

__forceinline int DATATBLS_GetMaxLevel(unsigned char nVersion, int nClass)
{
    if (nClass < 0 || nClass >= 8)
        nClass = 0;
    ExperienceTable* pTable = reinterpret_cast<ExperienceTable*>(&DATATBLS_GetDataTables(nVersion)->pLimit_1500);
    return (*pTable)[0].aMaxLevels[nClass];
}

inline unsigned char UNITS_GetVersion(D2UnitStrc* pUnit)
{
    return !pUnit ? (unsigned char)0 : pUnit->nVersion;
}

inline int SKILLS_GetSkillLevel(D2UnitStrc* pUnit, D2SkillStrc* const& pSkill, int bBonus)
{
    if (!pUnit || !pSkill)
        return 0;
    int nLevel = pSkill->nSkillLevel;
    if (bBonus && pSkill->nOwnerGUID == -1)
        nLevel += SKILLS_GetBonusSkillLevel(reinterpret_cast<Game_14024AAB0*>(pUnit), reinterpret_cast<Entry_14024AAB0*>(pSkill), 0);
    return D2_MIN(D2_MAX(nLevel, 0), DATATBLS_GetMaxLevel(UNITS_GetVersion(pUnit), 0));
}

inline int SKILLS_GetDamagePercent(unsigned char nVersion, int nSkillId, int nLevel)
{
    SkillsTxt_1401C79C0* pSkillsTxtRecord = reinterpret_cast<SkillsTxt_1401C79C0*>(sub_0000000140067390(nVersion, nSkillId));
    if (!pSkillsTxtRecord)
        return 0;
    if (nLevel <= 0)
        return 0;
    return pSkillsTxtRecord->dwDamage + (nLevel - 1) * pSkillsTxtRecord->dwLevelDamage;
}

inline int STATES_CheckStateMaskDamBlueOnUnit(D2UnitStrc* pUnit)
{
    return STATES_CheckStateMaskFlagsOnUnit(pUnit, DATATBLS_GetDataTables(UNITS_GetVersion(pUnit))->pDamBlueMask);
}

inline int STATES_CheckStateMaskDamRedOnUnit(D2UnitStrc* pUnit)
{
    return STATES_CheckStateMaskFlagsOnUnit(pUnit, DATATBLS_GetDataTables(UNITS_GetVersion(pUnit))->pDamRedMask);
}

inline void SKILLDESC_FormatDamageRange(int nMin, int nMax, char* pBuffer)
{
    if (nMin >= nMax)
        nMax = nMin + 1;
    sub_00000001401C0B90(pBuffer, nMin, nMax);
}

inline void STRING_Assign(String_1400357E0* pString, const char* pText)
{
    pString->assign(pText, *pText ? strlen(pText) : 0);
}

// 0x00000001401C79C0
void SKILLDESC_DrawShieldDamageLine(unsigned char nVersion, D2UnitStrc* pUnit, D2SkillStrc* pSkill, SkillsTxt_1401C79C0* pSkillsTxtRecord, int nSkillLevel, String_1400357E0* pText, int nUnused, int* pColor)
{
    if (!pSkill || !pSkillsTxtRecord)
        return;
    void* pInventory = sub_0000000140236970(reinterpret_cast<Unit*>(pUnit));
    D2UnitStrc* pItem;
    if (!INVENTORY_GetEquippedShield(pInventory, &pItem))
        return;

    Record_140214DE0* pItemsTxtRecord = sub_0000000140214DE0(nVersion, pItem ? pItem->dwClassId : -1);
    int nMin = pItemsTxtRecord->nMinDam;
    int nMax = pItemsTxtRecord->nMaxDam;
    D2SkillStrc* pHolyShield = SKILLS_GetSkillById(pUnit, 117, -1);
    if (pHolyShield && STATES_CheckState(pUnit, 101))
    {
        const int nLevel = SKILLS_GetSkillLevel(pUnit, pHolyShield, 1);
        nMin += SKILLS_GetMinPhysDamage(nVersion, pUnit, 117, nLevel, 1) >> 8;
        nMax += SKILLS_GetMaxPhysDamage(nVersion, pUnit, 117, nLevel, 1) >> 8;
    }
    *pColor = 0;
    int nDamagePercent = SKILLS_GetDamagePercent(nVersion, pSkillsTxtRecord->nSkillId, nSkillLevel);
    int nBonus = ITEMS_GetStrengthBonus(pItem);
    if (nBonus != 0)
        nDamagePercent += STATLIST_UnitGetStatValue(pUnit, 0, 0) * nBonus / 100;
    nBonus = ITEMS_GetDexBonus(pItem);
    if (nBonus != 0)
        nDamagePercent += STATLIST_UnitGetStatValue(pUnit, 2, 0) * nBonus / 100;
    nDamagePercent += STATLIST_UnitGetStatValue(pUnit, 25, 0);
    const int nMinPercent = STATLIST_UnitGetStatValue(pUnit, 18, 0);
    const int nMaxPercent = STATLIST_UnitGetStatValue(pUnit, 17, 0);
    if (STATES_CheckStateMaskDamBlueOnUnit(pUnit))
        *pColor = 3;
    if (STATES_CheckStateMaskDamRedOnUnit(pUnit))
        *pColor = 1;
    nDamagePercent = D2_MAX(nDamagePercent, -90);
    nMin += (nMin * nDamagePercent + nMinPercent) / 100;
    nMax += (nMax * nDamagePercent + nMaxPercent) / 100;
    char szText[32];
    SKILLDESC_FormatDamageRange(nMin, nMax, szText);
    STRING_Assign(pText, szText);
}
