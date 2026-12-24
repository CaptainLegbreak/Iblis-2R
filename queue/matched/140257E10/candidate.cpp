#include "D2Assert.h"
struct D2DataTablesStrc;
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;
    void* pUnused08;
};
// iblis: differs each slot is 0x10 bytes (the index is scaled by 16)
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
struct Record14029FB60
{
    char data[0x18C];
};
struct Tables140257E10
{
    char _unk0x00[0x1460];
    Record14029FB60* pRecords;
    int nRecords;
};

// Gives record nId of slot nSlot's table (ids start at 1), or null when out of range.
// 0x0000000140257E10
Record14029FB60* sub_0000000140257E10(unsigned char nSlot, int nId)
{
    D2_ASSERT(nSlot >= 1 && nSlot <= 3);
    if (nId > 0)
    {
        Tables140257E10* pTables = (Tables140257E10*)g_aDataTables[nSlot].pDataTables;
        if (nId < pTables->nRecords)
        {
            return &pTables->pRecords[nId];
        }
    }
    return 0;
}
