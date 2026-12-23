// iblis: std:c++17
#include "D2Assert.h"

struct D2SkillsTxt
{
    char _unk0x00[0x34];
    unsigned char nAuraTargetState;         // 0x34
    char _unk0x35[0x38 - 0x35];
    short nITypeA;                          // 0x38
};

struct D2SkillStrc
{
    D2SkillsTxt* pSkillsTxt;                // 0x00
};

struct D2SkillListStrc
{
    char _unk0x00[0x18];
    D2SkillStrc* pUsedSkill;                // 0x18
};

struct D2StatListStrc
{
    char _unk0x00[0x1C];
    int dwFlags;                            // 0x1C
};

struct D2UnitStrc
{
    char _unk0x00[0x88];
    D2StatListStrc* stats;            // 0x88
    char _unk0x90[0x100 - 0x90];
    D2SkillListStrc* pSkills;               // 0x100
    char _unk0x108[0x1BD - 0x108];
    unsigned char nDataSet;                 // 0x1BD
};

struct D2StatStrc
{
    unsigned short nLayer;                  // 0x00
    unsigned short nStat;                   // 0x02
    int nValue;                             // 0x04
};

struct D2DataTablesStrc
{
    char _unk0x00[0x1370];
    int nItemTypesTxtRecordCount;           // 0x1370
    char _unk0x1374[0x1380 - 0x1374];
    int nItemTypesEquivStride;                    // 0x1380
    unsigned int* pItemTypesEquivTable;   // 0x1388
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused08;                        // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
bool sub_0000000140280BD0(D2UnitStrc* pUnit);   // 0x0000000140280BD0
int sub_000000014026FA00(D2UnitStrc* pItem);   // 0x000000014026FA00
int sub_0000000140256420(D2StatListStrc* pStatList, int nStatId, D2StatStrc* pBuffer, int nBufferSize);   // 0x0000000140256420
// iblis: differs the same object, seen through the types this unit names
int IsA(D2UnitStrc* pItem, int nItemType);   // 0x0000000140273980
// iblis: differs the same object, seen through the types this unit names

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    // non-original: a loop that does nothing; it keeps the version and the type in the registers of a call
    for (int nOnce = 1; nOnce; --nOnce)
    {
    }
    return g_aDataTables[nVersion].pDataTables;
}

inline unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit)
{
    if (!pUnit)
    {
        return 0;
    }
    return pUnit->nDataSet;
}

inline int ITEMS_CheckTypeEquivalenceFromLUT(unsigned int* pEquivalenceLUT, int nItemType)
{
    return pEquivalenceLUT[nItemType >> 5] & (1 << (nItemType & 0x1F));
}

__forceinline unsigned int* ITEMS_TypeEquivalenceLUT(unsigned char nDataSet, int nItemTypeLUT)
{
    return DATATBLS_GetDataTables(nDataSet)->pItemTypesEquivTable + nItemTypeLUT * DATATBLS_GetDataTables(nDataSet)->nItemTypesEquivStride;
}

__forceinline int ITEMS_CheckType(unsigned char nDataSet, int nItemType1, int nItemType2)
{
    if (nItemType1 >= 0 && nItemType1 < DATATBLS_GetDataTables(nDataSet)->nItemTypesTxtRecordCount && nItemType2 >= 0 && nItemType2 < DATATBLS_GetDataTables(nDataSet)->nItemTypesTxtRecordCount)
    {
        return ITEMS_CheckTypeEquivalenceFromLUT(ITEMS_TypeEquivalenceLUT(nDataSet, nItemType1), nItemType2);
    }
    return 0;
}

__forceinline int STATLIST_CopyStats(D2UnitStrc* pUnit, int nStatId, D2StatStrc* pBuffer, int nBufferSize)
{
    D2_ASSERT(pUnit);
    D2StatListStrc* pStatList = pUnit->stats;
    if (!pStatList)
    {
        return 0;
    }
    if (pStatList->dwFlags >= 0)
    {
        return 0;
    }
    return sub_0000000140256420(pStatList, nStatId, pBuffer, nBufferSize);
}

inline D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    if (!pUnit->pSkills)
    {
        return nullptr;
    }
    return pUnit->pSkills->pUsedSkill;
}

// The best throwing mastery bonus of a skill for an item; tells the caller through pHasThrowBonus whether there is one.
// After Iblis-Codex's D2Common_11024.
// 0x0000000140294340
static __declspec(noinline) int D2Common_11024(D2UnitStrc* pUnit, D2UnitStrc* pItem, D2SkillStrc* pSkill, int nType, int* pHasThrowBonus)
{
    if (pHasThrowBonus)
    {
        *pHasThrowBonus = 0;
    }
    if (!pItem)
    {
        return 0;
    }
    if (!pSkill)
    {
        pSkill = UNITS_GetUsedSkill(pUnit);
    }
    if (!pSkill)
    {
        return 0;
    }
    if (!sub_000000014026FA00(pItem))
    {
        return 0;
    }

    D2SkillsTxt* pSkillsTxtRecord = pSkill->pSkillsTxt;
    if (!pSkillsTxtRecord || pSkillsTxtRecord->nITypeA <= 0 || !ITEMS_CheckType(UNITS_GetDataSet(pUnit), pSkillsTxtRecord->nITypeA, 0x30)
        || pSkillsTxtRecord->nAuraTargetState != 2)
    {
        return 0;
    }

    int nStatId;
    switch (nType)
    {
    case 0:
        nStatId = 0x159;
        break;
    case 1:
        nStatId = 0x15A;
        break;
    case 2:
        nStatId = 0x15B;
        break;
    case 3:
        nStatId = 0xA6;
        break;
    case 4:
        nStatId = 0xCE;
        break;
    case 5:
        nStatId = 0xCF;
        break;
    case 6:
        nStatId = 0xCB;
        break;
    default:
        return 0;
    }

    D2StatStrc aStats[32];
    const int nCount = STATLIST_CopyStats(pUnit, nStatId, aStats, 32);
    int nValue = 0x80000000;
    for (int i = 0; i < nCount; ++i)
    {
        if (IsA(pItem, aStats[i].nLayer) && aStats[i].nValue > nValue)
        {
            nValue = aStats[i].nValue;
        }
    }
    if (pHasThrowBonus)
    {
        *pHasThrowBonus = 1;
    }
    return nValue == 0x80000000 ? 0 : nValue;
}

inline D2SkillStrc* UNITS_GetUsedSkill2(D2UnitStrc* pUnit)
{
    if (!pUnit->pSkills)
    {
        return nullptr;
    }
    return pUnit->pSkills->pUsedSkill;
}

inline int STATLIST_CopyStats2(D2UnitStrc* pUnit, int nStatId, D2StatStrc* pBuffer, int nBufferSize)
{
    D2StatListStrc* pStatList = pUnit->stats;
    if (!pStatList)
    {
        return 0;
    }
    if (pStatList->dwFlags >= 0)
    {
        return 0;
    }
    return sub_0000000140256420(pStatList, nStatId, pBuffer, nBufferSize);
}

// The best mastery bonus a unit has for a weapon: for its attack rating, damage, critical strikes and two newer kinds.
// A mastery's layer holds the item type and, on top, whether it needs the state 0x140280BD0 tests or its absence.
// After Iblis-Codex's SKILLS_GetWeaponMasteryBonus.
// 0x00000001402945D0
int SKILLS_GetWeaponMasteryBonus(D2UnitStrc* pUnit, D2UnitStrc* pItem, D2SkillStrc* pSkill, int nType)
{
    if (!pUnit || !pItem)
    {
        return 0;
    }
    if (!pSkill)
    {
        pSkill = UNITS_GetUsedSkill2(pUnit);
    }
    int bHasThrowBonus = 0;
    const int nThrowBonus = D2Common_11024(pUnit, pItem, pSkill, nType, &bHasThrowBonus);
    if (bHasThrowBonus)
    {
        return nThrowBonus;
    }

    int nStatId;
    switch (nType)
    {
    case 0:
        nStatId = 0x156;
        break;
    case 1:
        nStatId = 0x157;
        break;
    case 2:
        nStatId = 0x158;
        break;
    case 6:
        nStatId = 0xCB;
        break;
    case 7:
        nStatId = 0xD1;
        break;
    default:
        return 0;
    }

    D2StatStrc aStats[32];
    const int nCount = STATLIST_CopyStats2(pUnit, nStatId, aStats, 32);
    int nValue = 0x80000000;
    const bool bState = sub_0000000140280BD0(pUnit);
    for (int i = 0; i < nCount; ++i)
    {
        const unsigned short nKind = aStats[i].nLayer >> 14;
        if (nKind == 2)
        {
            if (!bState)
            {
                continue;
            }
        }
        else if (nKind == 1)
        {
            if (bState)
            {
                continue;
            }
        }
        const unsigned short nItemType = aStats[i].nLayer & 0x3FFF;
        if (nItemType && !IsA(pItem, nItemType))
        {
            continue;
        }
        if (aStats[i].nValue > nValue)
        {
            nValue = aStats[i].nValue;
        }
    }
    return nValue == 0x80000000 ? 0 : nValue;
}
