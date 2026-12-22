#include "D2Assert.h"
typedef unsigned char uint8_t;

struct D2DataTablesStrc
{
    char unk0x00[0x2D0];
    unsigned long long nCount;              // 0x2D0
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

struct Unit140255130
{
    char unk0x00[0x1BD];
    unsigned char nSlot;                    // 0x1BD
};

int* sub_0000000140255130(Unit140255130* pUnit);   // 0x0000000140255130

__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

__forceinline uint8_t GetVersion_14029D4E0(Unit140255130* pUnit)
{
    return pUnit ? pUnit->nSlot : 0;
}

// 0x000000014029D4E0
int sub_000000014029D4E0(Unit140255130* pUnit)
{
    int* pBits = sub_0000000140255130(pUnit);
    if (!pBits)
        return 0;

    for (int i = 0; i < (int)((DATATBLS_GetDataTables(GetVersion_14029D4E0(pUnit))->nCount + 31) >> 5); ++i, ++pBits)
    {
        if (*pBits)
            return 1;
    }
    return 0;
}
