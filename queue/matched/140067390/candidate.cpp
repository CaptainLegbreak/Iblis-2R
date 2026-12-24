#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Record_1401B7560
{
    char aData[0x2EC];
};

struct D2DataTablesStrc
{
    char unk0x00[0x11B0];
    Record_1401B7560* pRecords_11E8;                    // 0x11E8
    unsigned long long nRecords_11F0;
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

// Returns the record for an id in the version's table, or null when the id is out of range.
// 0x0000000140067390
Record_1401B7560* sub_0000000140067390(uint8_t nVersion, int nId)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    if (nId >= 0)
    {
        D2DataTablesStrc* pDataTables = g_aDataTables[nVersion].pDataTables;
        if ((unsigned long long)nId < pDataTables->nRecords_11F0)
            return &pDataTables->pRecords_11E8[nId];
    }
    return nullptr;
}
