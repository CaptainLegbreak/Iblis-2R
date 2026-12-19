#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Record_140213090
{
    char aData[0x160];
};

struct D2DataTablesStrc
{
    char unk0x00[0x13A8];
    Record_140213090* pRecords_13A8;                  // 0x13A8
    unsigned long long nRecords_13A8;
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_0000000141E14C40[4];   // 0x0000000141E14C40

// Returns the record for an id in the version's table, or null when the id is out of range.
// 0x0000000140213090
Record_140213090* sub_0000000140213090(uint8_t nVersion, int nId)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    if (nId >= 0)
    {
        D2DataTablesStrc* pDataTables = g_0000000141E14C40[nVersion].pDataTables;
        if ((unsigned long long)nId < pDataTables->nRecords_13A8)
            return &pDataTables->pRecords_13A8[nId];
    }
    return nullptr;
}
