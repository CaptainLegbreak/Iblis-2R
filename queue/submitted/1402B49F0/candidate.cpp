#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Record_1402B49F0 { char aData[0x34]; };

struct D2DataTablesStrc
{
    char unk0x00[0x10B0];
    Record_1402B49F0* pRecords10B0;         // 0x10B0
    unsigned long long nRecords10B8;        // 0x10B8
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_0000000141E14C40[];   // 0x0000000141E14C40

// 0x00000001402B49F0
Record_1402B49F0* sub_00000001402B49F0(uint8_t nVersion, int nIndex)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    D2DataTablesStrc* pTables = g_0000000141E14C40[nVersion].pDataTables;
    if ((unsigned long long)(long long)nIndex >= pTables->nRecords10B8)
        return nullptr;
    return &pTables->pRecords10B0[nIndex];
}
