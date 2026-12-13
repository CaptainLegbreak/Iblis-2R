#include "D2Assert.h"

typedef unsigned char uint8_t;

struct D2DataTablesStrc
{
    char unk0x000[0x300];
    void* pEntries[43];                     // 0x300
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_0000000141E14C40[];   // 0x0000000141E14C40

inline D2DataTablesStrc* DATATBLS_GetDataTables(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_0000000141E14C40[nVersion].pDataTables;
}

struct Unit_14029D900
{
    char aPad000[0x1BD];
    uint8_t nVersion;   // 0x1BD
};

void* sub_000000014029D720(Unit_14029D900* pUnit, void* pEntry);   // 0x000000014029D720

// Passes table entry nEntry (0 to 42) of the unit's data version on to 0x14029D720.
// 0x000000014029D900
void* sub_000000014029D900(Unit_14029D900* pUnit, unsigned int nEntry)
{
    if (!pUnit || nEntry > 42)
        return nullptr;
    return sub_000000014029D720(pUnit, DATATBLS_GetDataTables(pUnit->nVersion)->pEntries[(int)nEntry]);
}
