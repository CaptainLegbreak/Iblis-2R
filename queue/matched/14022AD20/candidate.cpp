#include "D2Assert.h"
struct D2DataTablesStrc;
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;
    void* pUnused08;
};
// iblis: differs each slot is 0x10 bytes (the index is scaled by 16)
extern D2DataTablesSlotStrc g_0000000141E14C40[4];   // 0x0000000141E14C40
struct Record14022AD20
{
    char data[0x0C];
};
struct Tables14022AD20
{
    char _unk0x00[0x1428];
    Record14022AD20* pRecords;              // 0x1428
    unsigned long long nRecords;            // 0x1430
};

// Gives record nId of slot nSlot's table, or the first record when nId is out of range.
// 0x000000014022AD20
Record14022AD20* sub_000000014022AD20(unsigned char nSlot, int nId)
{
    D2_ASSERT(nSlot >= 1 && nSlot <= 3);
    Tables14022AD20* pTables = (Tables14022AD20*)g_0000000141E14C40[nSlot].pDataTables;
    if (nId >= 0 && (unsigned long long)nId < pTables->nRecords)
        return &pTables->pRecords[nId];
    return pTables->pRecords;
}
