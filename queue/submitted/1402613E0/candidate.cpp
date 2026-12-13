#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Record_1402613E0
{
    char data[0xC0];
};

struct D2DataTablesStrc
{
    char unk0x00[0x1678];
    Record_1402613E0* pRecords_1678;            // 0x1678
    unsigned long long nRecords_1680;           // 0x1680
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

// Returns record nIndex of the data version's 0xC0-byte table at 0x1678 (count at 0x1680), or null for -1 or out of range.
// 0x00000001402613E0
Record_1402613E0* sub_00000001402613E0(uint8_t nVersion, int nIndex)
{
    D2DataTablesStrc* pDataTables = DATATBLS_GetDataTables(nVersion);
    if (nIndex != -1 && (unsigned long long)nIndex < pDataTables->nRecords_1680)
        return &pDataTables->pRecords_1678[nIndex];
    return nullptr;
}
