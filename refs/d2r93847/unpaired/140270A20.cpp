// Online BVT step: asserts 0x1400BE2F0 holds, then runs the "client_online" step (0x1402719C0). Written from the
// disassembly.
#include "D2Assert.h"

bool sub_00000001400BE2F0();   // 0x00000001400BE2F0
void sub_00000001402719C0(const char* szName);   // 0x00000001402719C0

// 0x0000000140270A20
void sub_0000000140270A20(void* pUnused)
{
#line 187 "D2Client\\src\\Game\\BVT\\ProcessOnlineBVT.cpp"
    D2_ASSERT(sub_00000001400BE2F0());
    sub_00000001402719C0("client_online");
}
