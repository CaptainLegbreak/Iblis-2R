#include "D2Assert.h"
struct D2UnitStrc { int dwUnitType; };
int STATES_CheckStateMaskOnUnit(D2UnitStrc*, int); // 0x0000000140336280
int sub_0000000140336090(D2UnitStrc*); // 0x0000000140336090
// 0x000000014034A5C0
int UNITS_GetMaximumSpeed(D2UnitStrc* pUnit)
{
#line 223 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
    bool bFast = pUnit && pUnit->dwUnitType == 0 && STATES_CheckStateMaskOnUnit(pUnit, 0x27) && sub_0000000140336090(pUnit);
    return bFast ? 250 : 175;
}
