#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

struct Record_14025BCE0
{
    char unk0x00[0x98];
    short nRequiredState;                   // 0x98
    short aStates[2];                       // 0x9A
    char unk0x9E[0x12];
    unsigned int nStatOffset;               // 0xB0
};
Record_14025BCE0* sub_000000014025BCE0(uint8_t nVersion, uint32_t nIndex);   // 0x000000014025BCE0

struct Object_1402019A0;
int sub_00000001402C1D60(unsigned char version, Object_1402019A0* owner, void* stats, unsigned offset);   // 0x00000001402C1D60

struct D2DataTablesStrc
{
    char unk0x00[0x2D0];
    int nStatesTxtRecordCount;              // 0x2D0
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

inline D2DataTablesStrc* DATATBLS_GetDataTables(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

struct Unit_1403C64B0
{
    char unk0x00[0x106];
    uint8_t nDataVersion;                   // 0x106
};

struct Entry_1403C64B0
{
    int nUnknown;                           // 0x00
    int nIndex;                             // 0x04
};

inline int GetIndex_1403C64B0(Entry_1403C64B0* pEntry)
{
    int nIndex = -1;
    if (pEntry)
        nIndex = pEntry->nIndex;
    return nIndex;
}

inline bool HasRequired_1403C64B0(Unit_1403C64B0* pUnit, Object_1402019A0* pOwner, Entry_1403C64B0* pEntry, Record_14025BCE0* pRecord)
{
    if (!pRecord || pRecord->nRequiredState <= 0
        || pRecord->nRequiredState >= DATATBLS_GetDataTables(pUnit->nDataVersion)->nStatesTxtRecordCount)
        return false;
    return sub_00000001402C1D60(pUnit->nDataVersion, pOwner, pEntry, pRecord->nStatOffset) > 0;
}

// Tells whether the entry's record grants a valid state, or a required state the owner's stats satisfy.
// 0x00000001403C64B0
bool sub_00000001403C64B0(Unit_1403C64B0* pUnit, Object_1402019A0* pOwner, Entry_1403C64B0* pEntry)
{
    int nIndex = -1;
    int nFirst = nIndex;
    if (pEntry)
        nFirst = pEntry->nIndex;
    Record_14025BCE0* pRecord = sub_000000014025BCE0(pUnit->nDataVersion, nFirst);
    if (!pRecord)
        return false;
    bool bHasState = false;
    for (short nState : pRecord->aStates)
    {
        if (nState >= 1 && nState < DATATBLS_GetDataTables(pUnit->nDataVersion)->nStatesTxtRecordCount)
            bHasState = true;
    }
    if (pEntry)
        nIndex = pEntry->nIndex;
    pRecord = sub_000000014025BCE0(pUnit->nDataVersion, nIndex);
    if (HasRequired_1403C64B0(pUnit, pOwner, pEntry, pRecord))
        return true;
    if (bHasState)
        return true;
    return false;
}
