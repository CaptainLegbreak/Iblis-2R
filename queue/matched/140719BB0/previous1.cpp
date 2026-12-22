// Written by port/gen3.py from the disassembly.

void sub_0000000140718E00(void* p1, void* p2);   // 0x0000000140718E00
extern void* g_0000000141EF81C0;   // 0x0000000141EF81C0
extern void* g_0000000141EF81D0;   // 0x0000000141EF81D0

// 0x0000000140719BB0
void** sub_0000000140719BB0(void* p1, void** pOut)
{
    sub_0000000140718E00(p1, pOut);
    pOut[0] = g_0000000141EF81C0;
    pOut[1] = g_0000000141EF81D0;
    return pOut;
}
