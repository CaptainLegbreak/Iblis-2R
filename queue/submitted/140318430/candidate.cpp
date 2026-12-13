#include "D2Assert.h"

struct Unit_140318430
{
    int dwUnitType;                         // 0x00
    unsigned char padding[0x1BD - 4];
    unsigned char tableIndex;               // 0x1BD
};

void sub_0000000140318140(unsigned char nTableIndex, Unit_140318430* pUnit, void* pData, int nMode);   // 0x0000000140318140

// For a player unit, passes its table index, the unit and the data on to 0x140318140 with mode 1.
// 0x0000000140318430
void sub_0000000140318430(Unit_140318430* pUnit, void* pData)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pData);
    if (pUnit->dwUnitType == 0)
    {
        sub_0000000140318140(pUnit->tableIndex, pUnit, pData, 1);
    }
}
