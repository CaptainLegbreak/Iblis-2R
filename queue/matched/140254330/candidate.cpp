#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

struct D2TxtRecord_0000000140254330
{
    char unk0x00[0x168];
};

struct D2DataTablesStrc
{
    char unk0x00[0x1528];
    D2TxtRecord_0000000140254330* pRecords;     // 0x1548
    uint64_t nRecords;                          // 0x1550
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0

// 0x0000000140254330
D2TxtRecord_0000000140254330* sub_0000000140254330(uint8_t nVersion, uint32_t nIndex)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    D2DataTablesStrc* pDataTables = g_aDataTables[nVersion].pDataTables;
    D2_ASSERT(nIndex < pDataTables->nRecords);
    return &pDataTables->pRecords[nIndex];
}
