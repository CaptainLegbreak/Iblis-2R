#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

struct Record_140214DE0
{
    char unk0x00[0x98];
    short nRequiredState;                   // 0x98
    short aStates[2];                       // 0x9A
    char unk0x9E[0x12];
    unsigned int nStatOffset;               // 0xB0
};
Record_140214DE0* sub_0000000140214DE0(uint8_t nVersion, uint32_t nIndex);   // 0x0000000140214DE0

struct Object_1401B5340;
int sub_000000014028D990(unsigned char version, Object_1401B5340* owner, void* stats, unsigned offset);   // 0x000000014028D990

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

extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0

inline D2DataTablesStrc* DATATBLS_GetDataTables(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

struct Unit_14037A810
{
    char unk0x00[0x106];
    uint8_t nDataVersion;                   // 0x106
};

struct Entry_14037A810
{
    int nUnknown;                           // 0x00
    int nIndex;                             // 0x04
};

inline int GetIndex_14037A810(Entry_14037A810* pEntry)
{
    int nIndex = -1;
    if (pEntry)
        nIndex = pEntry->nIndex;
    return nIndex;
}

inline bool HasRequired_14037A810(Unit_14037A810* pUnit, Object_1401B5340* pOwner, Entry_14037A810* pEntry, Record_140214DE0* pRecord)
{
    if (!pRecord || pRecord->nRequiredState <= 0
        || pRecord->nRequiredState >= DATATBLS_GetDataTables(pUnit->nDataVersion)->nStatesTxtRecordCount)
        return false;
    return sub_000000014028D990(pUnit->nDataVersion, pOwner, pEntry, pRecord->nStatOffset) > 0;
}

// Tells whether the entry's record grants a valid state, or a required state the owner's stats satisfy.
// 0x000000014037A810
bool sub_000000014037A810(Unit_14037A810* pUnit, Object_1401B5340* pOwner, Entry_14037A810* pEntry)
{
    int nIndex = -1;
    int nFirst = nIndex;
    if (pEntry)
        nFirst = pEntry->nIndex;
    Record_140214DE0* pRecord = sub_0000000140214DE0(pUnit->nDataVersion, nFirst);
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
    pRecord = sub_0000000140214DE0(pUnit->nDataVersion, nIndex);
    if (HasRequired_14037A810(pUnit, pOwner, pEntry, pRecord))
        return true;
    if (bHasState)
        return true;
    return false;
}
