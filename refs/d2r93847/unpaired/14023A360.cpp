// Fog NarrowCast<unsigned char>(int), out of line: asserts the value fits.
#include "D2Assert.h"

// 0x000000014023A360
unsigned char sub_000000014023A360(int nValue)
{
    const unsigned char nResult = static_cast<unsigned char>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<int>(nResult) == nValue && nValue >= 0);
    return nResult;
}
