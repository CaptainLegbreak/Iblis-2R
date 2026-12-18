// 0x000000014034E140  UNITS_SetFlag: sets or clears bits of the unit's flags (D2MOO UNITS_SetFlag)
#include "D2Assert.h"

struct D2UnitStrc
{
    char _unk0x00[0x128];
    unsigned int dwFlags;                            // +0x128
};

// 0x000000014034E140
void UNITS_SetFlag(D2UnitStrc* pItem, int nFlag, int bSet)
{
#line 134 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pItem);
    if (!pItem)
    {
        return;
    }

    if (bSet)
    {
        pItem->dwFlags |= nFlag;
    }
    else
    {
        pItem->dwFlags &= ~nFlag;
    }
}
