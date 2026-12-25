#include "D2Assert.h"

struct D2StatListStrc
{
    char unk0x000[0x1C];
    int dwFlags;                            // 0x01C
    char unk0x020[0xAF0 - 0x20];
    unsigned int aStates[8];              // 0xAF0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x004[0x88 - 0x04];
    D2StatListStrc* stats;                  // 0x088
    char unk0x090[0x1BD - 0x90];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2DamageStrc
{
    char unk0x000[0x28];
    int dwPsnDamage;                        // 0x028
    char unk0x02C[0x3C - 0x2C];
    int dwStunLen;                          // 0x03C
    char unk0x040[0x118 - 0x40];
    int dwColdLen;                          // 0x118
    int dwFrzLen;                           // 0x11C
};
struct DamageContext
{
    char unk0x00[0x18];
    D2UnitStrc* pDefender;                  // 0x18
    char unk0x20[8];
    D2DamageStrc* pDamage;                  // 0x28
};
struct D2DataTablesStrc
{
    char unk0x000[0x298];
    int nStatesTxtRecordCount;              // 0x298
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

int STATLIST_UnitGetItemStatOrSkillStatValue(D2UnitStrc* unit, int stat, unsigned short layer);   // 0x000000014020E7C0

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}

inline int DATATBLS_GetStatesTxtRecordCount(unsigned char nVersion)
{
    return DATATBLS_GetDataTables(nVersion)->nStatesTxtRecordCount;
}

inline int STATLIST_CheckStateBit(D2UnitStrc* pUnit, int nState)
{
    D2StatListStrc* pStatList = pUnit->stats;
    if (pStatList && pStatList->dwFlags < 0)
        return pStatList->aStates[(unsigned int)nState >> 5] & (1u << ((unsigned int)nState & 31));
    return 0;
}

inline int STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    if (!pUnit)
        return 0;
    switch (pUnit->dwUnitType)
    {
    case 0:
    case 1:
    case 3:
        break;
    default:
        return 0;
    }
    if (nState < 0 || nState >= DATATBLS_GetStatesTxtRecordCount(pUnit->nItemsTxtVersion))
        return 0;
    return STATLIST_CheckStateBit(pUnit, nState);
}

// Takes from a hit what the defender can't suffer: cold and freezing (stat 153, or half of it with stat 118), and two more
// effects while a state keeps them away.
// 0x000000014034BB20
void sub_000000014034BB20(DamageContext* pContext)
{
    if (pContext->pDamage->dwColdLen > 0 || pContext->pDamage->dwFrzLen > 0)
    {
        if (STATLIST_UnitGetItemStatOrSkillStatValue(pContext->pDefender, 0x99, 0))
        {
            pContext->pDamage->dwColdLen = 0;
            pContext->pDamage->dwFrzLen = 0;
        }
        else if (STATLIST_UnitGetItemStatOrSkillStatValue(pContext->pDefender, 0x76, 0))
        {
            pContext->pDamage->dwColdLen /= 2;
            pContext->pDamage->dwFrzLen /= 2;
        }
    }
    if (pContext->pDamage->dwStunLen > 0 && STATES_CheckState(pContext->pDefender, 0x85))
        pContext->pDamage->dwStunLen = 0;
    if (pContext->pDamage->dwPsnDamage > 0 && STATES_CheckState(pContext->pDefender, 0x83))
        pContext->pDamage->dwPsnDamage = 0;
}
