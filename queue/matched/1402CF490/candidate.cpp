#include "D2Assert.h"

struct Unit_1402CF490
{
    int dwUnitType;                         // 0x00
    unsigned char padding[0x1BD - 4];
    unsigned char tableIndex;               // 0x1BD
};

void sub_00000001402CF1A0(unsigned char nTableIndex, Unit_1402CF490* pUnit, void* pData, int nMode);   // 0x00000001402CF1A0

// For a player unit, passes its table index, the unit and the data on to 0x1402CF1A0 with mode 1.
// 0x00000001402CF490
void sub_00000001402CF490(Unit_1402CF490* pUnit, void* pData)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pData);
    if (pUnit->dwUnitType == 0)
    {
        sub_00000001402CF1A0(pUnit->tableIndex, pUnit, pData, 1);
    }
}
