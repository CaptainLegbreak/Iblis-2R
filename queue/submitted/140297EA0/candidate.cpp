// Tells whether a unit of type 1 has the flag 0x20000000, on tables with more than 0xBD entries of the checked kind.
#include "D2Assert.h"
struct D2DataTablesStrc;

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

struct Tables_0000000140297EA0
{
    char _unk0x000[0x2D0];
    int nCount;                             // 0x2D0
};

struct Data_0000000140297EA0
{
    char _unk0x000[0x1C];
    int nState;                             // 0x01C
    char _unk0x020[0xB44 - 0x20];
    unsigned int dwFlags;                   // 0xB44
};

struct Unit_0000000140297EA0
{
    int nType;                              // 0x000
    char _unk0x004[0x88 - 0x4];
    Data_0000000140297EA0* pData;           // 0x088
    char _unk0x090[0x1BD - 0x90];
    unsigned char nSlot;                    // 0x1BD
};

// The item's flag 0x20000000, on tables with more than 0xBD entries of the checked kind.
inline unsigned int GetFlag_140297EA0(Unit_0000000140297EA0* pUnit)
{
    unsigned char nSlot = pUnit->nSlot;
    D2_ASSERT(nSlot >= 1 && nSlot <= 3);
    Tables_0000000140297EA0* pTables = (Tables_0000000140297EA0*)g_aDataTables[nSlot].pDataTables;
    if (pTables->nCount <= 0xBD)
        return 0;
    Data_0000000140297EA0* pData = pUnit->pData;
    if (!pData)
        return 0;
    if (pData->nState >= 0)
        return 0;
    return pData->dwFlags & 0x20000000;
}

// 0x0000000140297EA0
bool sub_0000000140297EA0(Unit_0000000140297EA0* pUnit)
{
    if (!pUnit || pUnit->nType != 1)
        return false;
    return GetFlag_140297EA0(pUnit) != 0;
}
