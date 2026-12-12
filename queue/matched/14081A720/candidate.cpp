// Written by port/gen3.py from the disassembly.

void sub_0000000140818A00(void* p1, void* p2);   // 0x0000000140818A00
extern void* g_0000000141EFBFF8;   // 0x0000000141EFBFF8
extern void* g_0000000141EFC138;   // 0x0000000141EFC138

// 0x000000014081A720
void** sub_000000014081A720(void* p1, void** pOut)
{
    sub_0000000140818A00(p1, pOut);
    pOut[0] = g_0000000141EFBFF8;
    pOut[1] = g_0000000141EFC138;
    return pOut;
}
