#include "D2Assert.h"

struct D2UnitStrc
{
    unsigned char pad0000[0x124];
    unsigned int dwFlags;
};

// 0x000000014034FF60
int UNITS_GetSequenceGraphicsChangeFlag(const D2UnitStrc* pUnit)
{
#line 63 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
    if (pUnit)
        return (pUnit->dwFlags >> 14) & 1;
    return 0;
}
