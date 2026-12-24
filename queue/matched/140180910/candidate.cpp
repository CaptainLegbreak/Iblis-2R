// Returns record nIndex (0x44 bytes each) of the table for data version 1 to 3, or null when the index is out of range;
// asserts on any other version.
#include "D2Assert.h"

struct Record_140180910
{
    char aData[0x44];
};
struct Table_140180910
{
    char aUnk000[0x290];
    Record_140180910* pRecords;                 // 0x2C8
    unsigned long long nRecords;                // 0x2D0
};
struct D2DataTablesStrc;
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

// 0x0000000140180910
Record_140180910* sub_0000000140180910(unsigned char nVersion, int nIndex)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    if (nIndex < 0)
        return nullptr;
    Table_140180910* pTable = (Table_140180910*)g_aDataTables[nVersion].pDataTables;
    if ((unsigned long long)nIndex >= pTable->nRecords)
        return nullptr;
    return &pTable->pRecords[nIndex];
}
