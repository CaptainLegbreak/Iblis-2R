#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Record_14006CAE0
{
    char aData[0x1FC];
};

struct D2DataTablesStrc
{
    char unk0x00[0xF90];
    Record_14006CAE0* pRecords_1368;                    // 0xF90
    unsigned long long nRecords_1368;
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_0000000141E14C40[4];   // 0x0000000141E14C40

// Returns the record for an id in the version's table, or null when the id is out of range.
// 0x000000014006CAE0
Record_14006CAE0* sub_000000014006CAE0(uint8_t nVersion, int nId)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    if (nId >= 0)
    {
        D2DataTablesStrc* pDataTables = g_0000000141E14C40[nVersion].pDataTables;
        if ((unsigned long long)nId < pDataTables->nRecords_1368)
            return &pDataTables->pRecords_1368[nId];
    }
    return nullptr;
}
