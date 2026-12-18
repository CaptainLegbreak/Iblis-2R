#include "D2Assert.h"
struct D2UnitStrc { unsigned char pad0000[0x138]; unsigned __int64 nTimestamp; };
// 0x000000014034B990
unsigned __int64 UNITS_GetTimestamp(const D2UnitStrc* pUnit)
{
#line 974 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
    return pUnit->nTimestamp;
}
