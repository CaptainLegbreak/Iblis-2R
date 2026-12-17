#include "D2Assert.h"

struct D2DynamicPathStrc;
struct D2UnitStrc
{
    int dwUnitType;
    unsigned char pad[0x34];
    D2DynamicPathStrc* pDynamicPath;
};

// 0x000000014034AE80
D2DynamicPathStrc* sub_000000014034AE80(D2UnitStrc* pUnit)
{
#line 374 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
#line 375 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pDynamicPath;
}

