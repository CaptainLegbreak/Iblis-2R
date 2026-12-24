#include "D2Assert.h"
struct D2DataTablesStrc;
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;
    void* pUnused08;
};
// iblis: differs each slot is 0x10 bytes (the index is scaled by 16)
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

struct Tables14024E600
{
    char _unk0x00[0x11D0];
    int* pCounts;                   // 0x1208
    char _unk0x1210[0x10];
    int nStride;                    // 0x1220
    char _unk0x1224[4];
    short* pValues;                 // 0x1228
};

// 0x000000014024E600
int sub_000000014024E600(unsigned char nSlot, unsigned int nGroup, int nIndex)
{
    if (nGroup > 7)
        return -1;
    D2_ASSERT(nSlot >= 1 && nSlot <= 3);
    if (nIndex < 0)
        return -1;
    Tables14024E600* pTables = (Tables14024E600*)g_aDataTables[nSlot].pDataTables;
    if (nIndex >= pTables->pCounts[(int)nGroup])
        return -1;
    return pTables->pValues[(int)(nGroup * pTables->nStride + nIndex)];
}
