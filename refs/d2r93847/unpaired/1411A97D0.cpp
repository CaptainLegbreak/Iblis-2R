// Name table lookup: asserts the type is below 0x18 and returns its entry in 0x142883950.
#include "D2Assert.h"

extern const char* const g_0000000142883950[0x18];   // 0x0000000142883950

// 0x00000001411A97D0
const char* sub_00000001411A97D0(unsigned int nType)
{
#line 40 "package_cache\\casc\\\\1.4.28\\\\src\\\\types.cpp"
    D2_ASSERT(nType < 0x18);
    return g_0000000142883950[nType];
}
