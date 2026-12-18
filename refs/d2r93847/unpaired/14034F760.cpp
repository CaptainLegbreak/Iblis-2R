// Units.cpp: bit 0 of the unit's flags at +0x128, asserting the unit. Written from the disassembly.
#include "D2Assert.h"

struct D2UnitStrc
{
    char _unk0x000[0x128];
    unsigned int dwFlags128;                          // +0x128
};

// 0x000000014034F760
unsigned int sub_000000014034F760(D2UnitStrc* pUnit)
{
#line 76 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
    if (!pUnit)
        return 0;
    return pUnit->dwFlags128 & 1;
}
