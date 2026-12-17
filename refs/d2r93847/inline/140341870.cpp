#include "D2R/Structs.h"

D2DynamicPathStrc* UNITS_GetDynamicPath(D2UnitStrc* pUnit); // 0x000000014034AE80

// Adapted from D2MOO's classic PATH_GetUnitCollisionPattern (MIT).
// 0x0000000140341870
int PATH_GetUnitCollisionPattern(D2UnitStrc* pUnit)
{
    return UNITS_GetDynamicPath(pUnit)->dwCollisionPattern;
}

