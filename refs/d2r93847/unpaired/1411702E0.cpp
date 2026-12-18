// Name table lookup: asserts the type is below 0x13 and returns its entry in 0x14287D5E0.
#include "D2Assert.h"

extern const char* const g_000000014287D5E0[0x13];   // 0x000000014287D5E0

// 0x00000001411702E0
const char* sub_00000001411702E0(unsigned char nType)
{
#line 47 "package_cache\\tact\\\\3.5.20\\\\src\\\\type_ops.cpp"
    D2_ASSERT(nType < 0x13);
    return g_000000014287D5E0[nType];
}
