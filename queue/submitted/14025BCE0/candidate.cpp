#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

struct Record_14025BCE0
{
    char data[0x1C0];
};

struct D2DataTablesStrc
{
    char unk0x00[0x15C0];
    Record_14025BCE0* pRecords;             // 0x15C0
    uint32_t nRecords;                      // 0x15C8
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

// Returns the record at nIndex in the data version's table at 0x15C0, or null when out of range.
// 0x000000014025BCE0
Record_14025BCE0* sub_000000014025BCE0(uint8_t nVersion, uint32_t nIndex)
{
    D2DataTablesStrc* pTables = DATATBLS_GetDataTables(nVersion);
    if (nIndex >= pTables->nRecords)
        return nullptr;
    return &pTables->pRecords[nIndex];
}
