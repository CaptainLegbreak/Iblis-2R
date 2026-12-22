// Written by port/gen3.py from the disassembly.

void sub_00000001412B9670(void* p1, void* p2);   // 0x00000001412B9670
extern void* g_0000000141F67E90;   // 0x0000000141F67E90
extern void* g_0000000141F67E38;   // 0x0000000141F67E38

// 0x00000001412BAD20
void** sub_00000001412BAD20(void* p1, void** pOut)
{
    sub_00000001412B9670(p1, pOut);
    pOut[0] = g_0000000141F67E90;
    pOut[1] = g_0000000141F67E38;
    return pOut;
}
