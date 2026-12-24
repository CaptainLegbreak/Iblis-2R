#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Record_140265E50
{
    char data[0x78];
};

struct D2DataTablesStrc
{
    char unk0x00[0x1140];
    Record_140265E50* pRecords;             // 0x1178
    unsigned long long nRecords;            // 0x1180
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

// Returns the record at nIndex in the data version's table at 0x1178, or null when out of range.
// 0x0000000140265E50
Record_140265E50* sub_0000000140265E50(uint8_t nVersion, int nIndex)
{
    D2DataTablesStrc* pTables = DATATBLS_GetDataTables(nVersion);
    if (nIndex < 0 || (unsigned long long)(long long)nIndex >= pTables->nRecords)
        return nullptr;
    return &pTables->pRecords[nIndex];
}
