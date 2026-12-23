#include "D2Assert.h"

struct D2UnitStrc;
struct D2InventoryStrc;
struct StatRecord_1400F94C0;

struct D2StatListStrc
{
    char _unk0x00[0x1C];
    unsigned int dwFlags;                   // 0x1C
    char _unk0x20[0x78 - 0x20];
    D2StatListStrc* pParent;                // 0x78
    char _unk0x80[0xE0 - 0x80];
    D2UnitStrc* pOwner;                     // 0xE0
};

struct D2UnitStrc
{
    char _unk0x00[0x88];
    D2StatListStrc* stats;            // 0x88
    char _unk0x90[0x1BD - 0x90];
    unsigned char nDataSet;                 // 0x1BD
};

struct D2SkillsTxt
{
    short nSkillId;                         // 0x00
    char _unk0x02[0x24 - 0x02];
    unsigned char nFlags;                   // 0x24
};

struct D2DataTablesStrc
{
    char _unk0x00[0x350];
    unsigned int* pStatesMaskAttBlue;       // 0x350
    unsigned int* pStatesMaskAttRed;        // 0x358
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused08;                        // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
void* sub_000000014027D6D0(D2UnitStrc* pUnit);   // 0x000000014027D6D0
D2UnitStrc* sub_0000000140286B70(D2InventoryStrc* pInventory);   // 0x0000000140286B70
// iblis: differs the same object, seen through the types this unit names
void sub_0000000140254D30(D2UnitStrc* pTarget, D2UnitStrc* pUnit, int bType);   // 0x0000000140254D30
// iblis: differs the same object, seen through the types this unit names
int sub_0000000140281FE0(D2UnitStrc* pUnit);   // 0x0000000140281FE0
void sub_0000000140252850(unsigned char nVersion, D2StatListStrc* pStatList);   // 0x0000000140252850
// iblis: differs the same object, seen through the types this unit names
StatRecord_1400F94C0* sub_00000001400F94C0(unsigned char nVersion, int nStatId);   // 0x00000001400F94C0
// iblis: differs the same object, seen through the types this unit names
int sub_0000000140250F10(D2StatListStrc* pStatList, int nLayerStat, StatRecord_1400F94C0* pRecord);   // 0x0000000140250F10
// iblis: differs the same object, seen through the types this unit names
int SKILLS_GetToHitFactor(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x0000000140292CD0
void* sub_000000014029D720(D2UnitStrc* pUnit, void* pStateMask);   // 0x000000014029D720
// iblis: differs the same object, seen through the types this unit names

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline D2UnitStrc* STATLIST_GetOwner(D2UnitStrc* pUnit, int* pStatNotDynamic)
{
    D2StatListStrc* pStatListEx = pUnit->stats;
    if (!pStatListEx)
    {
        *pStatNotDynamic = 0;
        return nullptr;
    }

    D2StatListStrc* pParent = pStatListEx->pParent;
    if (!pParent)
    {
        *pStatNotDynamic = 0;
        return nullptr;
    }

    if (!(pParent->dwFlags & 0x80000000))
    {
        *pStatNotDynamic = 0;
        return nullptr;
    }

    *pStatNotDynamic = !(pStatListEx->dwFlags & 0x40000000);
    return pParent->pOwner;
}

inline void STATLIST_ExpireUnitStatlist(D2UnitStrc* pUnit)
{
    if (pUnit->stats)
    {
        sub_0000000140252850(pUnit->nDataSet, pUnit->stats);
    }
}

inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer)
{
    if (!pUnit)
    {
        return 0;
    }

    D2StatListStrc* pStatList = pUnit->stats;
    if (!pStatList)
    {
        return 0;
    }

    StatRecord_1400F94C0* pRecord = sub_00000001400F94C0(pUnit->nDataSet, nStatId);
    if (!pRecord)
    {
        return 0;
    }

    return sub_0000000140250F10(pStatList, (nStatId << 16) | nLayer, pRecord);
}

inline int STATES_CheckStateMaskAttBlueOnUnit(D2UnitStrc* pUnit)
{
    return static_cast<int>(reinterpret_cast<long long>(sub_000000014029D720(pUnit, DATATBLS_GetDataTables(pUnit->nDataSet)->pStatesMaskAttBlue)));
}

inline int STATES_CheckStateMaskAttRedOnUnit(D2UnitStrc* pUnit)
{
    return static_cast<int>(reinterpret_cast<long long>(sub_000000014029D720(pUnit, DATATBLS_GetDataTables(pUnit->nDataSet)->pStatesMaskAttRed)));
}

// The attack rating a skill's description shows, and its colour: with the left hand weapon's stats, the skill's bonus and
// the states that raise or lower it.
// After Iblis-Codex's PLRSKILLS_DescAttackRating.
// 0x0000000140206500
void PLRSKILLS_DescAttackRating(void* pUnused, D2UnitStrc* pUnit, void* pArg, D2SkillsTxt* pSkillsTxtRecord, int nSkillLevel, int* pValue, int* pColor)
{
    D2InventoryStrc* pInventory = static_cast<D2InventoryStrc*>(sub_000000014027D6D0(pUnit));
    D2UnitStrc* pWeapon = nullptr;
    if (pInventory)
    {
        pWeapon = sub_0000000140286B70(pInventory);
    }

    *pValue = 0;
    *pColor = 0;
    if (!pUnit || !pArg)
    {
        return;
    }

    if (pWeapon)
    {
        int bStatNotDynamic = 0;
        D2UnitStrc* pOwner = STATLIST_GetOwner(pWeapon, &bStatNotDynamic);
        sub_0000000140254D30(pUnit, pWeapon, 0);
        *pValue = sub_0000000140281FE0(pUnit);
        if (pOwner)
        {
            sub_0000000140254D30(pUnit, pWeapon, bStatNotDynamic);
        }
        else
        {
            STATLIST_ExpireUnitStatlist(pWeapon);
        }
    }
    else
    {
        *pValue = sub_0000000140281FE0(pUnit);
    }

    const int nToHitPercent = STATLIST_UnitGetStatValue(pUnit, 119, 0);
    int nToHit = nToHitPercent + SKILLS_GetToHitFactor(pUnit, pSkillsTxtRecord->nSkillId, nSkillLevel);
    if (pSkillsTxtRecord->nFlags & 8)
    {
        const int nBonus = STATLIST_UnitGetStatValue(pUnit, 325, 0);
        if (nBonus)
        {
            nToHit += nBonus;
            *pColor = 3;
        }
    }

    *pValue += *pValue * nToHit / 100;
    if (STATES_CheckStateMaskAttBlueOnUnit(pUnit))
    {
        *pColor = 3;
    }

    if (STATES_CheckStateMaskAttRedOnUnit(pUnit))
    {
        *pColor = 1;
    }
}
