// 0x0000000140350260  D2Common\src\Units\Units.cpp
// Unit flag test: bit 16 of the unit's flags (+0x128), 0 for no unit (asserted).
#include "D2Assert.h"

struct D2UnitStrc
{
    char _unk0x000[0x128];
    unsigned int dwFlags;                            // +0x128
};

// 0x0000000140350260
int sub_0000000140350260(D2UnitStrc* pUnit)
{
    if (!pUnit)
    {
#line 76 "D2Common\\src\\Units\\Units.cpp"
        D2_ASSERT(pUnit);
        return 0;
    }

    return (pUnit->dwFlags >> 16) & 1;
}
