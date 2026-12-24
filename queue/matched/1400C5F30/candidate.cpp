#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Record_1400C5F30
{
    char aData[0x1CC];
};

struct D2DataTablesStrc
{
    char unk0x00[0x1120];
    Record_1400C5F30* pRecords_1368;                    // 0x1158
    unsigned long long nRecords_1368;
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

// Returns the record for an id in the version's table, or null when the id is out of range.
// 0x00000001400C5F30
Record_1400C5F30* sub_00000001400C5F30(uint8_t nVersion, int nId)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    if (nId >= 0)
    {
        D2DataTablesStrc* pDataTables = g_aDataTables[nVersion].pDataTables;
        if ((unsigned long long)nId < pDataTables->nRecords_1368)
            return &pDataTables->pRecords_1368[nId];
    }
    return nullptr;
}
