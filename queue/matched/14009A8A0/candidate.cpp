#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Record_14009A8A0
{
    char aData[0x1CC];
};

struct D2DataTablesStrc
{
    char unk0x00[0x13C8];
    Record_14009A8A0* pRecords_1368;                    // 0x13C8
    unsigned long long nRecords_1368;
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_0000000141E14C40[4];   // 0x0000000141E14C40

// Returns the record for an id in the version's table, or null when the id is out of range.
// 0x000000014009A8A0
Record_14009A8A0* sub_000000014009A8A0(uint8_t nVersion, int nId)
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
