#include "D2Assert.h"

struct Record_1400670E0
{
    char unk0x00[0x3C];
    unsigned char nFlags3C;                 // 0x3C
    char unk0x3D[0x01];
    unsigned char nFlags;                   // 0x3E
    char unk0x3F[0x1BD];
};
struct Linked_140067150
{
    char unk0x00[0xF0];
    unsigned char nFlagsF0;                 // 0xF0
    char unk0xF1[0x37];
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
struct D2StatListStrc
{
    char unk0x000[0x1C];
    int dwFlags;                            // 0x01C
    char unk0x020[0xAD0];
    unsigned int aStates[5];                // 0xAF0
};
struct D2MonsterDataStrc
{
    char unk0x00[0x1A];
    unsigned char nTypeFlag;                // 0x1A
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char unk0x008[0x04];
    int mode;                               // 0x00C
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char unk0x018[0x70];
    D2StatListStrc* stats;              // 0x088
    char unk0x090[0x94];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    char unk0x12C[0x91];
    unsigned char nVersion;                 // 0x1BD
};
Record_1400670E0* sub_00000001400670E0(unsigned char nVersion, int nId);   // 0x00000001400670E0
Linked_140067150* sub_0000000140067150(unsigned char nVersion, int nId);   // 0x0000000140067150

__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline int UnitGetType(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}

__forceinline bool STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    if (!pUnit)
        return false;
    switch (pUnit->dwUnitType)
    {
    case 0:
    case 1:
    case 3:
        break;
    default:
        return false;
    }
    if (nState < 0 || nState >= DATATBLS_GetDataTables(pUnit->nVersion)->nStatesTxtRecordCount)
        return false;
    D2StatListStrc* stats = pUnit->stats;
    if (!stats || stats->dwFlags >= 0)
        return false;
    if (stats->aStates[nState >> 5] & (1u << (nState & 31)))
        return true;
    return false;
}

inline int MONSTERS_HasLinkedFlag(unsigned char nVersion, int nClassId, int nFlag)
{
    Linked_140067150* pRecord = sub_0000000140067150(nVersion, nClassId);
    if (!pRecord)
        return 0;
    return pRecord->nFlagsF0 & (1 << nFlag);
}

inline int UNITS_CanBeTargeted(D2UnitStrc* pUnit)
{
    return pUnit->dwFlagEx & 4;
}

inline int SUNIT_IsDead(D2UnitStrc* pUnit)
{
    if (!pUnit || (pUnit->dwFlagEx & 0x10000))
        return 1;
    switch (pUnit->dwUnitType)
    {
    case 0:
        return pUnit->mode == 0 || pUnit->mode == 17;
    case 1:
        return pUnit->mode == 0 || pUnit->mode == 12;
    default:
        return (pUnit->secondaryFlags & 0x4000000) != 0;
    }
}

inline bool MONSTERUNIQUE_CheckMonTypeFlag(D2UnitStrc* pUnit, int nFlag)
{
    if (UnitGetType(pUnit) != 1)
        return false;
    D2MonsterDataStrc* pMonsterData = pUnit->pMonsterData;
    if (!pMonsterData)
        return false;
    if (pMonsterData->nTypeFlag & nFlag)
        return true;
    return false;
}

// Tells whether a monster may be picked as a target, with the caller choosing which kinds to leave out.
// 0x000000014023D130
bool sub_000000014023D130(D2UnitStrc* pUnit, bool bCheckState, bool bExcludeUnique, bool bExcludeBoss, bool bRequireFlag)
{
    if (!pUnit)
        return false;
    if (UnitGetType(pUnit) != 1)
        return false;
    if (bCheckState && STATES_CheckState(pUnit, 143))
        return false;
    if (STATES_CheckState(pUnit, 54))
        return false;
    const unsigned char nVersion = pUnit->nVersion;
    const int nClassId = pUnit->dwClassId;
    Record_1400670E0* pRecord = sub_00000001400670E0(nVersion, nClassId);
    if (!pRecord)
        return false;
    if (!MONSTERS_HasLinkedFlag(nVersion, nClassId, 2))
        return false;
    if (bExcludeBoss && (pRecord->nFlags3C & 0x40))
        return false;
    if (bRequireFlag && !(pRecord->nFlags & 1))
        return false;
    if (!UNITS_CanBeTargeted(pUnit) && !SUNIT_IsDead(pUnit))
        return false;
    if (bExcludeUnique && MONSTERUNIQUE_CheckMonTypeFlag(pUnit, 10))
        return false;
    return true;
}
