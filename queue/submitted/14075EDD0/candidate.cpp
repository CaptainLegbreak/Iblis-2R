// Written by port/gen3.py from the disassembly.

void sub_000000014075D7B0(void* p1, void* p2);   // 0x000000014075D7B0
extern void* g_0000000141EF8690;   // 0x0000000141EF8690
extern void* g_0000000141EF8688;   // 0x0000000141EF8688

// 0x000000014075EDD0
void** sub_000000014075EDD0(void* p1, void** pOut)
{
    sub_000000014075D7B0(p1, pOut);
    pOut[0] = g_0000000141EF8690;
    pOut[1] = g_0000000141EF8688;
    return pOut;
}
