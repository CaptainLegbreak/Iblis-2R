#include "D2Assert.h"

struct D2DataTablesStrc
{
    char unk0x00[0x390];
    void* p390;                             // 0x390
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_0000000141E14C40[4];   // 0x0000000141E14C40

struct Unit_1402844D0
{
    char aUnk00[0x1BD];
    unsigned char nTableVersion;            // 0x1BD
};

int sub_0000000140284320(Unit_1402844D0* pUnit);   // 0x0000000140284320
int sub_000000014029D720(Unit_1402844D0* pUnit, void* pTable);   // 0x000000014029D720
// iblis: differs this caller tests only eax after the call (test eax,eax), so the result is read as an int here

// True when the first check passes and the unit is not found in the version's table at +0x390.
// 0x00000001402844D0
bool sub_00000001402844D0(Unit_1402844D0* pUnit)
{
    if (sub_0000000140284320(pUnit))
    {
        D2_ASSERT(pUnit && pUnit->nTableVersion >= 1 && pUnit->nTableVersion <= 3);
        if (!sub_000000014029D720(pUnit, g_0000000141E14C40[pUnit->nTableVersion].pDataTables->p390))
            return true;
    }
    return false;
}
