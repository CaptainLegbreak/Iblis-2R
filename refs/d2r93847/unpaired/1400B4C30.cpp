// Fog NarrowCast<unsigned char>(long long), out of line: asserts the value fits.
#include "D2Assert.h"

// 0x00000001400B4C30
unsigned char sub_00000001400B4C30(long long nValue)
{
    const unsigned char nResult = static_cast<unsigned char>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<long long>(nResult) == nValue && nValue >= 0);
    return nResult;
}
