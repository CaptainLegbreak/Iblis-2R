// Stats.cpp: sets flag 0x100 on the unit's extended stat list (+0x1C), asserting the unit.
#include "D2Assert.h"

struct D2UnitStrc;

struct D2StatListExStrc
{
    char _unk0x00[0x1C];
    unsigned int dwFlags;                            // +0x1C
};

D2StatListExStrc* UNITS_GetStatListEx(D2UnitStrc* pUnit);   // 0x000000014034B870

// 0x00000001402F7BC0
void sub_00000001402F7BC0(D2UnitStrc* pUnit)
{
#line 2946 "D2Common\\src\\Stats\\Stats.cpp"
    D2_ASSERT(pUnit);
    if (!pUnit)
    {
        return;
    }

    D2StatListExStrc* pStatListEx = UNITS_GetStatListEx(pUnit);
    if (pStatListEx)
    {
        pStatListEx->dwFlags |= 0x100;
    }
}
