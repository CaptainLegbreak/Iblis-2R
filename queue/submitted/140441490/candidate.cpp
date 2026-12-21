#include "D2Assert.h"

typedef unsigned char uint8_t;

struct D2DataTablesStrc
{
    char unk0x000[0x2D0];
    int nFlagCount;                               // 0x2D0
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

inline D2DataTablesStrc* DATATBLS_GetDataTables(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

struct StatList
{
    unsigned char reserved[28];
    int flags;                              // 0x01C
    unsigned char pad020[0xB34 - 0x20];
    unsigned int nFlagsB34;                 // 0xB34
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char _unk0x04[0x84];
    StatList* stats;                        // 0x88
    char _unk0x90[0x12D];
    unsigned char tableIndex;               // 0x1BD
};

inline unsigned int GetFlag_140441490(D2UnitStrc* pUnit)
{
    if (pUnit)
    {
    switch (pUnit->dwUnitType)
    {
    case 0:
    case 1:
    case 3:
        if (DATATBLS_GetDataTables(pUnit->tableIndex)->nFlagCount > 0x36)
        {
            StatList* pData = pUnit->stats;
            if (pData && pData->flags < 0)
                return pData->nFlagsB34 & 0x400000;
        }
        break;
    }
    }
    return 0;
}

// True unless a player, monster or missile in a data version whose 0x2D0 value is over 54 has a negative +0x1C in its
// +0x88 data with flag 0x400000 set there.
// 0x0000000140441490
bool sub_0000000140441490(D2UnitStrc* pUnit)
{
    return GetFlag_140441490(pUnit) == 0;
}
