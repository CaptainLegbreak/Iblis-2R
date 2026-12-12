// Written by port/gen3.py from the disassembly.

void sub_000000014072F4D0(void* p1, void* p2);   // 0x000000014072F4D0
extern void* g_0000000141EF8360;   // 0x0000000141EF8360
extern void* g_0000000141EF8350;   // 0x0000000141EF8350

// 0x0000000140731860
void** sub_0000000140731860(void* p1, void** pOut)
{
    sub_000000014072F4D0(p1, pOut);
    pOut[0] = g_0000000141EF8360;
    pOut[1] = g_0000000141EF8350;
    return pOut;
}
