#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Record_140365B00
{
    char aPad00[0xC];
    int nValue;     // 0x0C
    char aPad10[0x24];
};

struct D2DataTablesStrc
{
    char unk0x0000[0x10B0];
    Record_140365B00* pRecords10B0;         // 0x10B0
    unsigned long long nRecords10B8;        // 0x10B8
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_0000000141E14C40[];   // 0x0000000141E14C40

inline D2DataTablesStrc* DATATBLS_GetDataTables(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_0000000141E14C40[nVersion].pDataTables;
}

// Returns the value at +0x0C of record nIndex in the data version's table at 0x10B0, or -1 when out of range.
// 0x0000000140365B00
int sub_0000000140365B00(uint8_t nVersion, int nIndex)
{
    D2DataTablesStrc* pDataTables = DATATBLS_GetDataTables(nVersion);
    if (nIndex >= 0 && nIndex < pDataTables->nRecords10B8)
        return pDataTables->pRecords10B0[nIndex].nValue;
    return -1;
}
