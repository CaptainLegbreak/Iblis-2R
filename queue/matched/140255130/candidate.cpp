#include "D2Assert.h"
struct D2DataTablesStrc;
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;
    void* pUnused08;
};
// iblis: differs each slot is 0x10 bytes (the index is scaled by 16)
extern D2DataTablesSlotStrc g_0000000141E14C40[4];   // 0x0000000141E14C40

struct Tables140255130
{
    char _unk0x00[0x2D0];
    int nCount;                     // 0x2D0
};

struct Data140255130
{
    char _unk0x00[0x1C];
    int nFlags;                     // 0x1C
    char _unk0x20[0xB10];
    int aBits[1];                   // 0xB30
};

struct Unit140255130
{
    char _unk0x00[0x88];
    Data140255130* pData;           // 0x88
    char _unk0x90[0x12D];
    unsigned char nSlot;            // 0x1BD
};

// Gives the bit words that follow the first table of slot nSlot's bit array, or null.
// 0x0000000140255130
int* sub_0000000140255130(Unit140255130* pUnit)
{
    if (pUnit)
    {
        Data140255130* pData = pUnit->pData;
        if (pData && pData->nFlags < 0)
        {
            unsigned char nSlot = pUnit->nSlot;
            D2_ASSERT(nSlot >= 1 && nSlot <= 3);
            Tables140255130* pTables = (Tables140255130*)g_0000000141E14C40[nSlot].pDataTables;
            return &pData->aBits[(pTables->nCount + 31) / 32];
        }
    }
    return 0;
}
