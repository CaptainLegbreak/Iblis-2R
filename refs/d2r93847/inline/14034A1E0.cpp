#include "D2Assert.h"
struct D2SeedStrc { unsigned int nLowSeed; unsigned int nHighSeed; };
struct D2UnitStrc { unsigned char pad0000[0x28]; D2SeedStrc pSeed; };
// 0x000000014034A1E0
D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit)
{
#line 803 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
    return &pUnit->pSeed;
}
