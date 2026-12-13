#include "D2Assert.h"
struct D2DataTablesStrc;
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;
    void* pUnused08;
};
// iblis: differs each slot is 0x10 bytes (the index is scaled by 16)
extern D2DataTablesSlotStrc g_0000000141E14C40[4];   // 0x0000000141E14C40
struct Tables140241190
{
    char _unk0x00[0x1500];
    int (*pGrid)[9];                        // 0x1500
};

// Reads cell [nRow + 1][nColumn] of slot nSlot's 9-column grid; a column above 7 reads column 0.
// 0x0000000140241190
int sub_0000000140241190(unsigned char nSlot, unsigned int nColumn, int nRow)
{
    if (nColumn > 7)
        nColumn = 0;
    D2_ASSERT(nSlot >= 1 && nSlot <= 3);
    Tables140241190* pTables = (Tables140241190*)g_0000000141E14C40[nSlot].pDataTables;
    return pTables->pGrid[nRow + 1][nColumn];
}
