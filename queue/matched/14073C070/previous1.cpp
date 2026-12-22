// Written by port/gen3.py from the disassembly.

void sub_000000014073B0A0(void* p1, void* p2);   // 0x000000014073B0A0
extern void* g_0000000141EF83F8;   // 0x0000000141EF83F8
extern void* g_0000000141EF8400;   // 0x0000000141EF8400

// 0x000000014073C070
void** sub_000000014073C070(void* p1, void** pOut)
{
    sub_000000014073B0A0(p1, pOut);
    pOut[0] = g_0000000141EF83F8;
    pOut[1] = g_0000000141EF8400;
    return pOut;
}
