// D2Common (States.cpp): asserts the unit, then returns 0x1402F62D0's value for it. Written from the disassembly.
#include "D2Assert.h"

struct D2UnitStrc;

void* sub_00000001402F62D0(D2UnitStrc* pUnit);   // 0x00000001402F62D0

// 0x00000001403352B0
void* sub_00000001403352B0(D2UnitStrc* pUnit)
{
#line 151 "D2Common\\src\\Stats\\States.cpp"
    D2_ASSERT(pUnit);
    return sub_00000001402F62D0(pUnit);
}
