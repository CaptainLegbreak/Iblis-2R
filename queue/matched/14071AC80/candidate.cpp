// Written by port/gen3.py from the disassembly.

void sub_000000014071A020(void* p1, void* p2);   // 0x000000014071A020
extern void* g_0000000141EF81E8;   // 0x0000000141EF81E8
extern void* g_0000000141EF81E0;   // 0x0000000141EF81E0

// 0x000000014071AC80
void** sub_000000014071AC80(void* p1, void** pOut)
{
    sub_000000014071A020(p1, pOut);
    pOut[0] = g_0000000141EF81E8;
    pOut[1] = g_0000000141EF81E0;
    return pOut;
}
