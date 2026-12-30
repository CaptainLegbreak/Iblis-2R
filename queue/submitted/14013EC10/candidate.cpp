#include "D2Assert.h"

struct D2DataTablesStrc
{
    char p000[0x298];
    int nStatesTxtRecordCount;              // 0x298
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;
    void* pUnused;
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

struct D2StatListStrc
{
    char p000[0x1C];
    int dwFlags;                            // 0x01C
    char p020[0xAD0];
    unsigned int aStates[8];                // 0xAF0
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char p004[0x84];
    D2StatListStrc* stats;            // 0x088
    char p090[0x12D];
    unsigned char nVersion;                 // 0x1BD
};

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

extern int g_PlayerIndex;   // 0x0000000141DD2314
void* sub_000000014006B290(int nId);   // 0x000000014006B290
// iblis: differs the same object under the type this unit uses

inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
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

// Whether a unit other than the player's own has state 0xD1.
// 0x000000014013EC10
bool sub_000000014013EC10(D2UnitStrc* pUnit)
{
    bool bResult = false;
    if (pUnit && pUnit != sub_000000014006B290(g_PlayerIndex))
        bResult = STATES_CheckState(pUnit, 0xD1) != 0;
    return bResult;
}
