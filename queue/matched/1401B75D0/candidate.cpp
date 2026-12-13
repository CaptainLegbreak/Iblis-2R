// Returns record nIndex (0x44 bytes each) of the table for data version 1 to 3, or null when the index is out of range;
// asserts on any other version.
#include "D2Assert.h"

struct Record_1401B75D0
{
    char aData[0x44];
};
struct Table_1401B75D0
{
    char aUnk000[0x2C8];
    Record_1401B75D0* pRecords;                 // 0x2C8
    unsigned long long nRecords;                // 0x2D0
};
struct D2DataTablesStrc;
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_0000000141E14C40[4];   // 0x0000000141E14C40

// 0x00000001401B75D0
Record_1401B75D0* sub_00000001401B75D0(unsigned char nVersion, int nIndex)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    if (nIndex < 0)
        return nullptr;
    Table_1401B75D0* pTable = (Table_1401B75D0*)g_0000000141E14C40[nVersion].pDataTables;
    if ((unsigned long long)nIndex >= pTable->nRecords)
        return nullptr;
    return &pTable->pRecords[nIndex];
}
