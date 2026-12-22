#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

struct Record_1402D6080
{
    char data[0x24];
};

struct D2DataTablesStrc
{
    char unk0x00[0x1A30];
    uint64_t nRecords;                      // 0x1A30
    char unk0x1A38[0x10];
    Record_1402D6080* pRecords;             // 0x1A48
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

// Returns the 0x24-byte record at nIndex in the data version's table at 0x1A48, or null when out of range.
// 0x00000001402D6080
Record_1402D6080* sub_00000001402D6080(uint8_t nVersion, uint32_t nIndex)
{
    D2DataTablesStrc* pTables = DATATBLS_GetDataTables(nVersion);
    if (nIndex >= pTables->nRecords)
        return nullptr;
    return &pTables->pRecords[nIndex];
}
