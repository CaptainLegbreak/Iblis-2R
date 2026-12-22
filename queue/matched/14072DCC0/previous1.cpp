// Written by port/gen3.py from the disassembly.

void sub_000000014072CE50(void* p1, void* p2);   // 0x000000014072CE50
extern void* g_0000000141EF8320;   // 0x0000000141EF8320
extern void* g_0000000141EF8330;   // 0x0000000141EF8330

// 0x000000014072DCC0
void** sub_000000014072DCC0(void* p1, void** pOut)
{
    sub_000000014072CE50(p1, pOut);
    pOut[0] = g_0000000141EF8320;
    pOut[1] = g_0000000141EF8330;
    return pOut;
}
