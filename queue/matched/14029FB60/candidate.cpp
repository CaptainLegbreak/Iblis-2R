#include "D2Assert.h"
struct D2DataTablesStrc;
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;
    void* pUnused08;
};
// iblis: differs each slot is 0x10 bytes (the index is scaled by 16)
extern D2DataTablesSlotStrc g_0000000141E14C40[4];   // 0x0000000141E14C40
struct Record14029FB60
{
    char data[0x194];
};
struct Tables14029FB60
{
    char _unk0x00[0x1480];
    Record14029FB60* pRecords;
    int nRecords;
};

// Gives record nId of slot nSlot's table (ids start at 1), or null when out of range.
// 0x000000014029FB60
Record14029FB60* sub_000000014029FB60(unsigned char nSlot, int nId)
{
    D2_ASSERT(nSlot >= 1 && nSlot <= 3);
    if (nId > 0)
    {
        Tables14029FB60* pTables = (Tables14029FB60*)g_0000000141E14C40[nSlot].pDataTables;
        if (nId < pTables->nRecords)
        {
            return &pTables->pRecords[nId];
        }
    }
    return 0;
}
