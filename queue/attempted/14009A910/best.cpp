#include "D2Assert.h"

struct UniqueRecord
{
    char _unk0x0[0x15c];
};
struct D2DataTablesStrc
{
    char _unk0x0[0x13e8];
    UniqueRecord* pRecords;
    unsigned long long nRecords;
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_0000000141E14C40[];   // 0x0000000141E14C40

// Returns the record for an id in the given data version's table, or null when the id is out of range.
// 0x000000014009A910
UniqueRecord* sub_000000014009A910(unsigned char nVersion, int nId)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    D2DataTablesStrc* pDataTables = g_0000000141E14C40[nVersion].pDataTables;
    if (nId >= 0 && nId < pDataTables->nRecords)
        return &pDataTables->pRecords[nId];
    return 0;
}
