// Fog NarrowCast<int>(long long), out of line: asserts the value fits.
#include "D2Assert.h"

// 0x0000000140084970
int sub_0000000140084970(long long nValue)
{
    const int nResult = static_cast<int>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<long long>(nResult) == nValue && nResult >= 0);
    return nResult;
}
