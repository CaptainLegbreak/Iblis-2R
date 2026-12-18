#include "D2Assert.h"
#include "D2R/Structs.h"

// 0x00000001403497F0
D2UnitStrc* UNITS_GetChangeNextUnit(const D2UnitStrc* pUnit)
{
#line 258 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
    return pUnit->pChangeNextUnit;
}

