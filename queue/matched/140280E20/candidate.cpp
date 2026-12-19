#include "D2Assert.h"

struct D2ObjectData140280E20Strc
{
    char unk0x00[0x10];
    void* p10;                              // 0x10
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x10 - 0x04];
    D2ObjectData140280E20Strc* pObjectData; // 0x10
};

// 0x0000000140280E20
void* sub_0000000140280E20(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    if (pUnit->dwUnitType == 2)
        return pUnit->pObjectData->p10;
    // Actual Codex Units.cpp1875 has unconditional fatal else after valid object return.
    D2_ASSERT(false);
}
