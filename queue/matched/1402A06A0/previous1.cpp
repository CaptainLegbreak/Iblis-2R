#include "D2Assert.h"
struct D2DataTablesStrc;
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;
    void* pUnused08;
};
// iblis: differs each slot is 0x10 bytes (the index is scaled by 16)
extern D2DataTablesSlotStrc g_0000000141E14C40[4];   // 0x0000000141E14C40
struct Record1402A06A0
{
    char data[0x9C];
};
struct Tables1402A06A0
{
    char _unk0x00[0x1488];
    int nRecords;
    char _unk0x148C[0x34];
    Record1402A06A0* pRecords;
};

// Gives record nId of slot nSlot's table (ids start at 0), or null when out of range.
// 0x00000001402A06A0
Record1402A06A0* sub_00000001402A06A0(unsigned char nSlot, int nId)
{
    D2_ASSERT(nSlot >= 1 && nSlot <= 3);
    if (nId >= 0)
    {
        Tables1402A06A0* pTables = (Tables1402A06A0*)g_0000000141E14C40[nSlot].pDataTables;
        if (nId < pTables->nRecords)
        {
            return &pTables->pRecords[nId];
        }
    }
    return 0;
}
