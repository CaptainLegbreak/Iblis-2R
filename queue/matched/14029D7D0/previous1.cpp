#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

struct D2DataTablesStrc
{
    char unk0x000[0x2D0];
    int nFlagCount;                         // 0x2D0
    char unk0x2D4[0x360 - 0x2D4];
    uint32_t* pFlagBits;                    // 0x360
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_0000000141E14C40[];   // 0x0000000141E14C40
extern int g_000000014165ABB0[];   // 0x000000014165ABB0

// Returns the masked bit nIndex of the version's flag bitmap, or 0 when the index is negative or past the end.
// 0x000000014029D7D0
uint32_t sub_000000014029D7D0(uint8_t nVersion, int nIndex)
{
    if (nIndex < 0)
        return 0;
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    D2DataTablesStrc* pDataTables = g_0000000141E14C40[nVersion].pDataTables;
    if (nIndex >= pDataTables->nFlagCount)
        return 0;
    return pDataTables->pFlagBits[nIndex >> 5] & g_000000014165ABB0[nIndex & 31];
}
