#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Record_140215A40
{
    char aData[0x8C];
};

struct D2DataTablesStrc
{
    char unk0x00[0x15E8];
    Record_140215A40* pRecords_1608;         // 0x1608
    unsigned long long nRecords_1608;       // 0x1610
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

// Returns the record for a one-based id in the version's table, or null when the id is out of range.
// 0x0000000140215A40
Record_140215A40* sub_0000000140215A40(uint8_t nVersion, int nId)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    D2DataTablesStrc* pDataTables = g_aDataTables[nVersion].pDataTables;
    D2_ASSERT(pDataTables->nRecords_1608);
    if (nId > 0 && (unsigned long long)nId <= pDataTables->nRecords_1608)
        return &pDataTables->pRecords_1608[nId - 1];
    return nullptr;
}
