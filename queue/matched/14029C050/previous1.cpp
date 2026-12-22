#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

struct D2TxtRecord_000000014029C050
{
    char unk0x00[0x168];
};

struct D2DataTablesStrc
{
    char unk0x00[0x1548];
    D2TxtRecord_000000014029C050* pRecords;     // 0x1548
    uint64_t nRecords;                          // 0x1550
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_0000000141E14C40[];   // 0x0000000141E14C40

// 0x000000014029C050
D2TxtRecord_000000014029C050* sub_000000014029C050(uint8_t nVersion, uint32_t nIndex)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    D2DataTablesStrc* pDataTables = g_0000000141E14C40[nVersion].pDataTables;
    D2_ASSERT(nIndex < pDataTables->nRecords);
    return &pDataTables->pRecords[nIndex];
}
