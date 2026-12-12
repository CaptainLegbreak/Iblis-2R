// Written by port/gen3.py from the disassembly.

void sub_0000000140752EA0(void* p1, void* p2);   // 0x0000000140752EA0
extern void* g_0000000141EF8590;   // 0x0000000141EF8590
extern void* g_0000000141EF85A0;   // 0x0000000141EF85A0

// 0x0000000140753F30
void** sub_0000000140753F30(void* p1, void** pOut)
{
    sub_0000000140752EA0(p1, pOut);
    pOut[0] = g_0000000141EF8590;
    pOut[1] = g_0000000141EF85A0;
    return pOut;
}
