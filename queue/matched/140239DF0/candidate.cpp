// Tells whether a player unit, on tables with more than 207 entries of the checked kind, has a client whose state allows the kind-2 check.
#include "D2Assert.h"
struct D2DataTablesStrc;

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

struct Tables_0000000140239DF0
{
    char _unk0x000[0x298];
    int nCount;                             // 0x2D0
};

struct Data_0000000140239DF0
{
    char _unk0x000[0x1C];
    int nState;                             // 0x01C
    char _unk0x020[0xB08 - 0x20];
    unsigned int dwFlags;                   // 0xB48
};

struct Unit_0000000140239DF0
{
    int nType;                              // 0x000
    char _unk0x004[0x88 - 0x4];
    Data_0000000140239DF0* pData;           // 0x088
    char _unk0x090[0x1BD - 0x90];
    unsigned char nSlot;                    // 0x1BD
};

struct Unit;
int STATLIST_GetUnitAlignment(Unit* p);   // 0x000000014020F240

// 0x0000000140239DF0
bool sub_0000000140239DF0(Unit_0000000140239DF0* pUnit)
{
    if (!pUnit || pUnit->nType != 1)
        return false;

    unsigned char nSlot = pUnit->nSlot;
    D2_ASSERT(nSlot >= 1 && nSlot <= 3);
    Tables_0000000140239DF0* pTables = (Tables_0000000140239DF0*)g_aDataTables[nSlot].pDataTables;
    if (pTables->nCount <= 0xCF)
        return false;

    Data_0000000140239DF0* pData = pUnit->pData;
    if (!pData || pData->nState >= 0 || !(pData->dwFlags & 0x8000))
        return false;

    if (STATLIST_GetUnitAlignment((Unit*)&pUnit->nType) != 2)
        return false;

    return true;
}
