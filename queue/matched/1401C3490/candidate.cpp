#include "D2Assert.h"

struct D2InventoryStrc;
struct D2StatListStrc;
struct StatRecord_1400DD5D0;

struct D2SkillsTxt
{
    short nSkillId;                         // 0x00
    char _unk0x02[0x24 - 0x02];
    unsigned char nFlags;                   // 0x24
};

struct D2SkillStrc
{
    D2SkillsTxt* pSkillsTxt;                // 0x00
};

struct D2UnitStrc
{
    char _unk0x00[0x88];
    D2StatListStrc* stats;            // 0x88
    char _unk0x90[0x1BD - 0x90];
    unsigned char nDataSet;                 // 0x1BD
};

struct D2DataTablesStrc
{
    char _unk0x00[0x318];
    const unsigned int* pAttBlueStateMask;  // 0x350
    const unsigned int* pAttRedStateMask;   // 0x358
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused08;                        // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
int sub_000000014023B040(D2UnitStrc* pUnit);   // 0x000000014023B040
D2InventoryStrc* sub_0000000140236970(D2UnitStrc* pUnit);   // 0x0000000140236970
// iblis: differs the same object, seen through the types this unit names
D2UnitStrc* sub_000000014023FBB0(D2InventoryStrc* pInventory);   // 0x000000014023FBB0
// iblis: differs the same object, seen through the types this unit names
int sub_0000000140227820(D2UnitStrc* pItem);   // 0x0000000140227820
int sub_000000014024D610(D2UnitStrc* pUnit, D2UnitStrc* pItem, D2SkillStrc* pSkill, int nType);   // 0x000000014024D610
int STATLIST_UnitGetItemStatOrSkillStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x000000014020E7C0
int SKILLS_GetToHitFactor(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x000000014024BD10
StatRecord_1400DD5D0* sub_00000001400DD5D0(unsigned char nVersion, int nStatId);   // 0x00000001400DD5D0
// iblis: differs the same object, seen through the types this unit names
int sub_000000014020BB70(D2StatListStrc* pStatList, int nLayerStat, StatRecord_1400DD5D0* pRecord);   // 0x000000014020BB70
// iblis: differs the same object, seen through the types this unit names
int sub_0000000140255A00(D2UnitStrc* pUnit, const unsigned int* pStateMask);   // 0x0000000140255A00
// iblis: differs the same object, seen through the types this unit names

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

__forceinline int STATES_CheckStateMaskAttBlueOnUnit(D2UnitStrc* pUnit)
{
    return sub_0000000140255A00(pUnit, DATATBLS_GetDataTables(pUnit->nDataSet)->pAttBlueStateMask);
}

__forceinline int STATES_CheckStateMaskAttRedOnUnit(D2UnitStrc* pUnit)
{
    return sub_0000000140255A00(pUnit, DATATBLS_GetDataTables(pUnit->nDataSet)->pAttRedStateMask);
}

inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer)
{
    D2StatListStrc* pStatList = pUnit->stats;
    if (!pStatList)
    {
        return 0;
    }
    StatRecord_1400DD5D0* pRecord = sub_00000001400DD5D0(pUnit->nDataSet, nStatId);
    if (!pRecord)
    {
        return 0;
    }
    return sub_000000014020BB70(pStatList, (nStatId << 16) | nLayer, pRecord);
}

// The attack rating a skill's description shows and its color (3 raised, 1 lowered).
// After Iblis-Codex's SKILLDESC_GetAttackRatingValues.
// 0x00000001401C3490
void SKILLDESC_GetAttackRatingValues(D2UnitStrc* pUnit, int* pValue, int* pColor, int nLevel, D2SkillStrc* pSkill, D2UnitStrc* pItem)
{
    if (!pUnit || !pSkill)
    {
        return;
    }
    D2SkillsTxt* pSkillsTxt = pSkill->pSkillsTxt;
    if (!pSkillsTxt)
    {
        return;
    }

    *pColor = 0;
    *pValue = sub_000000014023B040(pUnit);
    if (!pItem)
    {
        if (D2InventoryStrc* pInventory = sub_0000000140236970(pUnit))
        {
            pItem = sub_000000014023FBB0(pInventory);
        }
    }
    if (pItem && sub_0000000140227820(pItem) == 0x26)
    {
        *pValue = 0;
        *pColor = 0;
    }

    int nBonus = sub_000000014024D610(pUnit, pItem, pSkill, 0);
    nBonus += STATLIST_UnitGetItemStatOrSkillStatValue(pUnit, 0x77, 0);
    nBonus += SKILLS_GetToHitFactor(pUnit, pSkillsTxt->nSkillId, nLevel);
    if (pSkillsTxt->nFlags & 8)
    {
        const int nProgressive = STATLIST_UnitGetStatValue(pUnit, 0x145, 0);
        if (nProgressive)
        {
            nBonus += nProgressive;
            *pColor = 3;
        }
    }
    *pValue += *pValue * nBonus / 100;

    if (STATES_CheckStateMaskAttBlueOnUnit(pUnit))
    {
        *pColor = 3;
    }
    if (STATES_CheckStateMaskAttRedOnUnit(pUnit))
    {
        *pColor = 1;
    }
}
