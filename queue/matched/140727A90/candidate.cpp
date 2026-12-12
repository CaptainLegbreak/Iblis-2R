// Written by port/gen3.py from the disassembly.

void sub_0000000140725B20(void* p1, void* p2);   // 0x0000000140725B20
extern void* g_0000000141EF8298;   // 0x0000000141EF8298
extern void* g_0000000141EF82B0;   // 0x0000000141EF82B0

// 0x0000000140727A90
void** sub_0000000140727A90(void* p1, void** pOut)
{
    sub_0000000140725B20(p1, pOut);
    pOut[0] = g_0000000141EF8298;
    pOut[1] = g_0000000141EF82B0;
    return pOut;
}
