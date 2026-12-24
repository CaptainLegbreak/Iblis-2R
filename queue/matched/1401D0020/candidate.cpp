#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Record_1401D0020
{
    char aData[0x160];
};

struct D2DataTablesStrc
{
    char unk0x00[0x1388];
    Record_1401D0020* pRecords_13A8;                  // 0x13A8
    unsigned long long nRecords_13A8;
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

// Returns the record for an id in the version's table, or null when the id is out of range.
// 0x00000001401D0020
Record_1401D0020* sub_00000001401D0020(uint8_t nVersion, int nId)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    if (nId >= 0)
    {
        D2DataTablesStrc* pDataTables = g_aDataTables[nVersion].pDataTables;
        if ((unsigned long long)nId < pDataTables->nRecords_13A8)
            return &pDataTables->pRecords_13A8[nId];
    }
    return nullptr;
}
