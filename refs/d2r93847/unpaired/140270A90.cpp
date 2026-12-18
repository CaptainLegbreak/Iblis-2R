// Online BVT check: asserts that the BVT mode global 0x142A233F4 is 2 and that 0x142A233C4 is set. Written from the
// disassembly.
#include "D2Assert.h"

extern int g_0000000142A233F4;   // 0x0000000142A233F4
extern int g_0000000142A233C4;   // 0x0000000142A233C4

// 0x0000000140270A90
void sub_0000000140270A90(void* pUnused)
{
#line 169 "D2Client\\src\\Game\\BVT\\ProcessOnlineBVT.cpp"
    D2_ASSERT(g_0000000142A233F4 == 2 && g_0000000142A233C4 != 0);
}
