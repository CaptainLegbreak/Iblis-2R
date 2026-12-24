#include "D2Assert.h"
typedef unsigned char uint8_t;

struct D2DataTablesStrc
{
    char unk0x00[0x298];
    unsigned long long nCount;              // 0x2D0
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0

struct Unit14020F2F0
{
    char unk0x00[0x1BD];
    unsigned char nSlot;                    // 0x1BD
};

int* sub_000000014020F2F0(Unit14020F2F0* pUnit);   // 0x000000014020F2F0

__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

__forceinline uint8_t GetVersion_1402557C0(Unit14020F2F0* pUnit)
{
    return pUnit ? pUnit->nSlot : 0;
}

// 0x00000001402557C0
int sub_00000001402557C0(Unit14020F2F0* pUnit)
{
    int* pBits = sub_000000014020F2F0(pUnit);
    if (!pBits)
        return 0;

    for (int i = 0; i < (int)((DATATBLS_GetDataTables(GetVersion_1402557C0(pUnit))->nCount + 31) >> 5); ++i, ++pBits)
    {
        if (*pBits)
            return 1;
    }
    return 0;
}
