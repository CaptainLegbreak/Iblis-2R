#include "D2Assert.h"
struct D2GfxLightStrc;
struct D2UnitStrc { unsigned char pad0000[0xA8]; D2GfxLightStrc* pLight; };
// 0x000000014034A580
D2GfxLightStrc* UNITS_GetLight(const D2UnitStrc* pUnit)
{
#line 1028 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
    return pUnit->pLight;
}
