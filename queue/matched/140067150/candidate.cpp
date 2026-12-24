#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Record_140067150
{
    char unk0x00[0x4C];
    short nLinkId;                          // 0x4C
    char unk0x4E[0x1FC - 0x4E];
};

struct MonsterStats
{
    char aData[0x128];
};

struct D2DataTablesStrc
{
    char unk0x000[0xF58];
    Record_140067150* pRecords_F90;         // 0xF90
    unsigned long long nRecords_F98;        // 0xF98
    char unk0xFA0[0xFD0 - 0xFA0];
    MonsterStats* pLinked_FD0;          // 0xFD0
    unsigned long long nLinked_FD8;         // 0xFD8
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

// Looks up a record by index and returns the linked record its id at +0x4C points to,
// or null when either index is out of range.
// 0x0000000140067150
MonsterStats* sub_0000000140067150(uint8_t nVersion, int nIndex)
{
    D2DataTablesStrc* pDataTables = DATATBLS_GetDataTables(nVersion);
    if (nIndex < 0)
        return nullptr;
    if ((unsigned long long)nIndex >= pDataTables->nRecords_F98)
        return nullptr;
    Record_140067150* pRecord = &pDataTables->pRecords_F90[nIndex];
    short nLinkId = pRecord->nLinkId;
    if (nLinkId < 0)
        return nullptr;
    if ((unsigned long long)nLinkId >= pDataTables->nLinked_FD8)
        return nullptr;
    return &pDataTables->pLinked_FD0[nLinkId];
}
