#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned long long uint64_t;

struct D2TxtRecord_000000014025D010
{
    char unk0x00[0x48];
};

struct D2DataTablesStrc;

struct Tables_14025D010
{
    char unk0x00[0x1638];
    D2TxtRecord_000000014025D010* pRecords;     // 0x1638
    uint64_t nRecords;                          // 0x1640
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_0000000141E14C40[];   // 0x0000000141E14C40

// Returns the record for a 1-based id, or null when the id is out of range.
// 0x000000014025D010
D2TxtRecord_000000014025D010* sub_000000014025D010(uint8_t nVersion, int nId)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    if (nId <= 0)
        return 0;
    Tables_14025D010* pDataTables = (Tables_14025D010*)g_0000000141E14C40[nVersion].pDataTables;
    if ((uint64_t)nId > pDataTables->nRecords)
        return 0;
    return &pDataTables->pRecords[nId - 1];
}
