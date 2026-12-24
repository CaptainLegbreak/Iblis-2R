#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Record_14026CC70 { char aData[0x3C]; };

struct D2DataTablesStrc
{
    char unk0x00[0x1078];
    Record_14026CC70* pRecords10B0;         // 0x10B0
    unsigned long long nRecords10B8;        // 0x10B8
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0

// 0x000000014026CC70
Record_14026CC70* sub_000000014026CC70(uint8_t nVersion, int nIndex)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    D2DataTablesStrc* pTables = g_aDataTables[nVersion].pDataTables;
    if ((unsigned long long)(long long)nIndex >= pTables->nRecords10B8)
        return nullptr;
    return &pTables->pRecords10B0[nIndex];
}
