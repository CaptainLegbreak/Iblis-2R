// Written by port/gen3.py from the disassembly.

void sub_00000001407366B0(void* p1, void* p2);   // 0x00000001407366B0
extern void* g_0000000141EF83A0;   // 0x0000000141EF83A0
extern void* g_0000000141EF83A8;   // 0x0000000141EF83A8

// 0x0000000140737930
void** sub_0000000140737930(void* p1, void** pOut)
{
    sub_00000001407366B0(p1, pOut);
    pOut[0] = g_0000000141EF83A0;
    pOut[1] = g_0000000141EF83A8;
    return pOut;
}
