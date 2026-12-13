#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Record_140362190
{
    char data[0x20];
};

struct D2DataTablesStrc
{
    char unk0x00[0x1300];
    int nRecords;                           // 0x1300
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

// Returns entry nIndex of the array, bounded by the record count of the data version's table at 0x1300.
// 0x0000000140362190
Record_140362190* sub_0000000140362190(uint8_t nVersion, Record_140362190** ppRecords, int nIndex)
{
    if (nIndex >= 0 && nIndex < DATATBLS_GetDataTables(nVersion)->nRecords)
        return &(*ppRecords)[nIndex];
    return nullptr;
}
