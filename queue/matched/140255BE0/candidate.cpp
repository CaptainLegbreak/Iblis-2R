#include "D2Assert.h"

typedef unsigned char uint8_t;

struct D2DataTablesStrc
{
    char unk0x000[0x2C8];
    void* pEntries[43];                     // 0x300
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0

inline D2DataTablesStrc* DATATBLS_GetDataTables(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

struct Unit_140255BE0
{
    char aPad000[0x1BD];
    uint8_t nVersion;   // 0x1BD
};

void* sub_0000000140255A00(Unit_140255BE0* pUnit, void* pEntry);   // 0x0000000140255A00

// Passes table entry nEntry (0 to 42) of the unit's data version on to 0x140255A00.
// 0x0000000140255BE0
void* sub_0000000140255BE0(Unit_140255BE0* pUnit, unsigned int nEntry)
{
    if (!pUnit || nEntry > 42)
        return nullptr;
    return sub_0000000140255A00(pUnit, DATATBLS_GetDataTables(pUnit->nVersion)->pEntries[(int)nEntry]);
}
