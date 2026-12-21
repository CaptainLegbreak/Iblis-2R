#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Record_1402B6AF0
{
    char aData[0x94];
};

struct D2DataTablesStrc
{
    char unk0x00[0xFB0];
    Record_1402B6AF0* pRecords_FB0;                    // 0xFB0
    unsigned long long nRecords_FB0;
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

// Returns the record for an id in the version's table, or null when the id is out of range.
// 0x00000001402B6AF0
Record_1402B6AF0* sub_00000001402B6AF0(uint8_t nVersion, int nId)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    if (nId >= 0)
    {
        D2DataTablesStrc* pDataTables = g_aDataTables[nVersion].pDataTables;
        if ((unsigned long long)nId < pDataTables->nRecords_FB0)
            return &pDataTables->pRecords_FB0[nId];
    }
    return nullptr;
}
