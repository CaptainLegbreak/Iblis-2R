// Setter of the global 0x1434F3980, asserting the value. Written from the disassembly.
#include "D2Assert.h"

extern void* g_00000001434F3980;   // 0x00000001434F3980

// 0x0000000140D7AAE0
void sub_0000000140D7AAE0(void* pValue)
{
#line 658 "D2Glue\\src\\unit_debugging.cpp"
    D2_ASSERT(pValue);
    g_00000001434F3980 = pValue;
}
