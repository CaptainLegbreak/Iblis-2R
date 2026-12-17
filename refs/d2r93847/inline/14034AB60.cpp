#include "D2Assert.h"

// Animation-mode field terminology follows D2MOO (MIT); this is the D2R offset.
struct D2UnitStrc
{
    unsigned char pad0[0x0c];
    unsigned int dwAnimMode;
};

// 0x000000014034AB60
unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit)
{
#line 330 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
    return pUnit ? pUnit->dwAnimMode : 0;
}
