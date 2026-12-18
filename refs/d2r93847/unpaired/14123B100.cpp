// Setter of the global 0x142888FB8, asserting the value. Written from the disassembly.
#include "D2Assert.h"

extern void* g_0000000142888FB8;   // 0x0000000142888FB8

// 0x000000014123B100
void sub_000000014123B100(void* pValue)
{
#line 24 "Storm\\Storm\\src\\StormLog.cpp"
    D2_ASSERT(pValue);
    g_0000000142888FB8 = pValue;
}
