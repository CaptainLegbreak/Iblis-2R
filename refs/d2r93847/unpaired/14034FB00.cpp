// Units.cpp: whether any of the given bits is set in the unit's flags (+0x128); 0 for a null unit (asserted).
#include "D2Assert.h"

struct D2UnitStrc
{
    char _unk0x000[0x128];
    unsigned int dwFlags;                            // +0x128
};

// 0x000000014034FB00
int sub_000000014034FB00(D2UnitStrc* pUnit, unsigned int dwMask)
{
#line 76 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
    if (!pUnit)
    {
        return 0;
    }

    return (pUnit->dwFlags & dwMask) != 0;
}
