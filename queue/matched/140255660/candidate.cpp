#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

struct D2DataTablesStrc
{
    char unk0x000[0x298];
    int nFlagCount;                         // 0x2D0
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

struct Data_140255660
{
    char unk0x000[0x1C];
    int nFlags;                             // 0x1C
    char unk0x020[0xAF0 - 0x20];
    uint32_t aBits[1];                      // 0xB30
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x004[0x88 - 0x004];
    Data_140255660* stats;                  // 0x088
    char unk0x090[0x1BD - 0x090];
    uint8_t tableIndex;                     // 0x1BD
};

extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0
extern int g_dwBitMasks[];   // 0x0000000141578EC0

inline D2DataTablesStrc* DATATBLS_GetDataTables(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

// Returns the unit's own flag bit nIndex (masked), for players, monsters and objects whose data keeps its own
// flags; 0 for any other unit, a negative index or one past the version's flag count.
// 0x0000000140255660
uint32_t sub_0000000140255660(D2UnitStrc* pUnit, int nIndex)
{
    if (!pUnit)
        return 0;
    switch (pUnit->dwUnitType)
    {
    case 0:
    case 1:
    case 3:
        break;
    default:
        return 0;
    }
    if (nIndex < 0)
        return 0;
    if (nIndex >= DATATBLS_GetDataTables(pUnit->tableIndex)->nFlagCount)
        return 0;
    Data_140255660* pData = pUnit->stats;
    if (!pData || pData->nFlags >= 0 || nIndex >= 0x1FF)
        return 0;
    return pData->aBits[nIndex >> 5] & g_dwBitMasks[nIndex & 31];
}
