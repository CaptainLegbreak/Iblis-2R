#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Record_14006CB50
{
    char unk0x00[0x4C];
    short nLinkId;                          // 0x4C
    char unk0x4E[0x1FC - 0x4E];
};

struct Linked_14006CB50
{
    char aData[0x128];
};

struct D2DataTablesStrc
{
    char unk0x000[0xF90];
    Record_14006CB50* pRecords_F90;         // 0xF90
    unsigned long long nRecords_F98;        // 0xF98
    char unk0xFA0[0xFD0 - 0xFA0];
    Linked_14006CB50* pLinked_FD0;          // 0xFD0
    unsigned long long nLinked_FD8;         // 0xFD8
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_0000000141E14C40[];   // 0x0000000141E14C40

inline D2DataTablesStrc* DATATBLS_GetDataTables(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_0000000141E14C40[nVersion].pDataTables;
}

// Looks up a record by index and returns the linked record its id at +0x4C points to,
// or null when either index is out of range.
// 0x000000014006CB50
Linked_14006CB50* sub_000000014006CB50(uint8_t nVersion, int nIndex)
{
    D2DataTablesStrc* pDataTables = DATATBLS_GetDataTables(nVersion);
    if (nIndex < 0)
        return nullptr;
    if ((unsigned long long)nIndex >= pDataTables->nRecords_F98)
        return nullptr;
    Record_14006CB50* pRecord = &pDataTables->pRecords_F90[nIndex];
    short nLinkId = pRecord->nLinkId;
    if (nLinkId < 0)
        return nullptr;
    if ((unsigned long long)nLinkId >= pDataTables->nLinked_FD8)
        return nullptr;
    return &pDataTables->pLinked_FD0[nLinkId];
}
