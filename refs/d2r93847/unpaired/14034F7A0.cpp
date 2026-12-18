// Units.cpp: bit 0 of the unit's flags at +0x124, asserting the unit. Written from the disassembly.
#include "D2Assert.h"

struct D2UnitStrc
{
    char _unk0x000[0x124];
    unsigned int dwFlags124;                          // +0x124
};

// 0x000000014034F7A0
unsigned int sub_000000014034F7A0(D2UnitStrc* pUnit)
{
#line 63 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
    if (!pUnit)
        return 0;
    return pUnit->dwFlags124 & 1;
}
