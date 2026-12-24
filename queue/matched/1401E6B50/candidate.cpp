#include "D2Assert.h"
struct D2DataTablesStrc;
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;
    void* pUnused08;
};
// iblis: differs each slot is 0x10 bytes (the index is scaled by 16)
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
struct Record14022AD20
{
    char data[0x0C];
};
struct Tables1401E6B50
{
    char _unk0x00[0x1408];
    Record14022AD20* pRecords;              // 0x1428
    unsigned long long nRecords;            // 0x1430
};

// Gives record nId of slot nSlot's table, or the first record when nId is out of range.
// 0x00000001401E6B50
Record14022AD20* sub_00000001401E6B50(unsigned char nSlot, int nId)
{
    D2_ASSERT(nSlot >= 1 && nSlot <= 3);
    Tables1401E6B50* pTables = (Tables1401E6B50*)g_aDataTables[nSlot].pDataTables;
    if (nId >= 0 && (unsigned long long)nId < pTables->nRecords)
        return &pTables->pRecords[nId];
    return pTables->pRecords;
}
