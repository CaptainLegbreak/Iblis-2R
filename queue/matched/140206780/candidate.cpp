#include "D2Assert.h"

struct D2InventoryStrc;
struct D2StatListStrc
{
    char _unk0x00[0x1C];
    int dwFlags;                            // 0x1C, the top bit marks an extended list
    char _unk0x20[0xB30 - 0x20];
    unsigned int aStates[8];            // 0xB30
};
struct StatRecord_1400F94C0;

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
    unsigned int type;                      // 0x00
    char _unk0x04[0x88 - 0x04];
    D2StatListStrc* stats;            // 0x88
    char _unk0x90[0x1BD - 0x90];
    unsigned char nDataSet;                 // 0x1BD
};

struct D2DataTablesStrc
{
    char _unk0x00[0x2D0];
    int nStates;                            // 0x2D0
    char _unk0x2D4[0x350 - 0x2D4];
    const unsigned int* pAttBlueStateMask;  // 0x350
    const unsigned int* pAttRedStateMask;   // 0x358
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused08;                        // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
int sub_0000000140281FE0(D2UnitStrc* pUnit);   // 0x0000000140281FE0
D2InventoryStrc* sub_000000014027D6D0(D2UnitStrc* pUnit);   // 0x000000014027D6D0
// iblis: differs the same object, seen through the types this unit names
D2UnitStrc* sub_0000000140286B70(D2InventoryStrc* pInventory);   // 0x0000000140286B70
// iblis: differs the same object, seen through the types this unit names
int sub_000000014026E6D0(D2UnitStrc* pItem);   // 0x000000014026E6D0
int SKILLS_GetWeaponMasteryBonus(D2UnitStrc* pUnit, D2UnitStrc* pItem, D2SkillStrc* pSkill, int nType);   // 0x00000001402945D0
int STATLIST_UnitGetItemStatOrSkillStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x0000000140254600
int SKILLS_GetToHitFactor(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x0000000140292CD0
StatRecord_1400F94C0* sub_00000001400F94C0(unsigned char nVersion, int nStatId);   // 0x00000001400F94C0
// iblis: differs the same object, seen through the types this unit names
int sub_0000000140250F10(D2StatListStrc* pStatList, int nLayerStat, StatRecord_1400F94C0* pRecord);   // 0x0000000140250F10
// iblis: differs the same object, seen through the types this unit names
int sub_000000014029D720(D2UnitStrc* pUnit, const unsigned int* pStateMask);   // 0x000000014029D720
// iblis: differs the same object, seen through the types this unit names

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
inline unsigned char UNITS_GetDataSet(D2UnitStrc* pUnit)
{
    return pUnit ? pUnit->nDataSet : 0;
}

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

__forceinline int STATES_CheckStateMaskAttBlueOnUnit(D2UnitStrc* pUnit)
{
    return sub_000000014029D720(pUnit, DATATBLS_GetDataTables(UNITS_GetDataSet(pUnit))->pAttBlueStateMask);
}

__forceinline int STATES_CheckStateMaskAttRedOnUnit(D2UnitStrc* pUnit)
{
    return sub_000000014029D720(pUnit, DATATBLS_GetDataTables(pUnit->nDataSet)->pAttRedStateMask);
}

// Tells whether a player, monster or missile is in a state.
inline bool STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    if (!pUnit)
        return false;
    switch (pUnit->type)
    {
    case 0:
    case 1:
    case 3:
        break;
    default:
        return false;
    }
    if (nState >= DATATBLS_GetDataTables(pUnit->nDataSet)->nStates)
        return false;
    D2StatListStrc* pStatList = pUnit->stats;
    if (!pStatList || pStatList->dwFlags >= 0)
        return false;
    if (pStatList->aStates[nState / 32] & (1u << (nState % 32)))
        return true;
    return false;
}

// The attack rating a weapon skill's description shows and its color (3 raised, 1 lowered); the weapon mastery counts
// only in state 78.
// 0x0000000140206780
void sub_0000000140206780(D2UnitStrc* pUnit, int* pValue, int* pColor, int nLevel, D2SkillStrc* pSkill)
{
    D2UnitStrc* pItem = nullptr;
    if (!pSkill)
        return;
    D2SkillsTxt* pSkillsTxt = pSkill->pSkillsTxt;
    if (!pSkillsTxt)
        return;
    *pValue = sub_0000000140281FE0(pUnit);
    if (D2InventoryStrc* pInventory = sub_000000014027D6D0(pUnit))
    {
        pItem = sub_0000000140286B70(pInventory);
        if (pItem && sub_000000014026E6D0(pItem) == 0x26)
        {
            *pValue = 0;
            *pColor = 0;
        }
    }
    int nBonus = 0;
    if (STATES_CheckState(pUnit, 78))
        nBonus = SKILLS_GetWeaponMasteryBonus(pUnit, pItem, pSkill, 0);
    nBonus += STATLIST_UnitGetItemStatOrSkillStatValue(pUnit, 0x77, 0);
    nBonus += SKILLS_GetToHitFactor(pUnit, pSkillsTxt->nSkillId, nLevel);
    *pValue += *pValue * nBonus / 100;
    *pColor = 0;
    if (STATES_CheckStateMaskAttBlueOnUnit(pUnit))
        *pColor = 3;
    if (STATES_CheckStateMaskAttRedOnUnit(pUnit))
        *pColor = 1;
}
