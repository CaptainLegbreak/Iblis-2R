#include "D2Assert.h"
struct D2DataTablesStrc;
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;
    void* pUnused08;
};
// iblis: differs each slot is 0x10 bytes (the index is scaled by 16)
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
struct Record1402A06A0
{
    char data[0x9C];
};
struct Tables140258950
{
    char _unk0x00[0x1468];
    int nRecords;
    char _unk0x148C[0x34];
    Record1402A06A0* pRecords;
};

// Gives record nId of slot nSlot's table (ids start at 0), or null when out of range.
// 0x0000000140258950
Record1402A06A0* sub_0000000140258950(unsigned char nSlot, int nId)
{
    D2_ASSERT(nSlot >= 1 && nSlot <= 3);
    if (nId >= 0)
    {
        Tables140258950* pTables = (Tables140258950*)g_aDataTables[nSlot].pDataTables;
        if (nId < pTables->nRecords)
        {
            return &pTables->pRecords[nId];
        }
    }
    return 0;
}
