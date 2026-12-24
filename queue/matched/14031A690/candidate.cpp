#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Record_14031A690
{
    char aPad00[0xC];
    int nValue;     // 0x0C
    char aPad10[0x2C];
};

struct D2DataTablesStrc
{
    char unk0x0000[0x1078];
    Record_14031A690* pRecords10B0;         // 0x10B0
    unsigned long long nRecords10B8;        // 0x10B8
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0

inline D2DataTablesStrc* DATATBLS_GetDataTables(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

// Returns the value at +0x0C of record nIndex in the data version's table at 0x10B0, or -1 when out of range.
// 0x000000014031A690
int sub_000000014031A690(uint8_t nVersion, int nIndex)
{
    D2DataTablesStrc* pDataTables = DATATBLS_GetDataTables(nVersion);
    if (nIndex >= 0 && nIndex < pDataTables->nRecords10B8)
        return pDataTables->pRecords10B0[nIndex].nValue;
    return -1;
}
