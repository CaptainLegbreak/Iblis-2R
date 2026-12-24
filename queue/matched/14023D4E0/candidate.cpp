#include "D2Assert.h"

struct D2DataTablesStrc
{
    char unk0x00[0x358];
    void* p390;                             // 0x390
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

struct Unit_14023D4E0
{
    char aUnk00[0x1BD];
    unsigned char nTableVersion;            // 0x1BD
};

int sub_000000014023D330(Unit_14023D4E0* pUnit);   // 0x000000014023D330
int sub_0000000140255A00(Unit_14023D4E0* pUnit, void* pTable);   // 0x0000000140255A00
// iblis: differs this caller tests only eax after the call (test eax,eax), so the result is read as an int here

// True when the first check passes and the unit is not found in the version's table at +0x390.
// 0x000000014023D4E0
bool sub_000000014023D4E0(Unit_14023D4E0* pUnit)
{
    if (sub_000000014023D330(pUnit))
    {
        D2_ASSERT(pUnit && pUnit->nTableVersion >= 1 && pUnit->nTableVersion <= 3);
        if (!sub_0000000140255A00(pUnit, g_aDataTables[pUnit->nTableVersion].pDataTables->p390))
            return true;
    }
    return false;
}
