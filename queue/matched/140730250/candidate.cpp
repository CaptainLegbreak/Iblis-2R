// Written by port/gen3.py from the disassembly.

void sub_000000014072F4D0(void* p1, void* p2);   // 0x000000014072F4D0
extern void* g_0000000141EF8358;   // 0x0000000141EF8358
extern void* g_0000000141EF8340;   // 0x0000000141EF8340

// 0x0000000140730250
void** sub_0000000140730250(void* p1, void** pOut)
{
    sub_000000014072F4D0(p1, pOut);
    pOut[0] = g_0000000141EF8358;
    pOut[1] = g_0000000141EF8340;
    return pOut;
}
