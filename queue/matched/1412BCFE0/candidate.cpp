// Written by port/gen3.py from the disassembly.

void sub_00000001412B9670(void* p1, void* p2);   // 0x00000001412B9670
extern void* g_0000000141F67E80;   // 0x0000000141F67E80
extern void* g_0000000141F67E88;   // 0x0000000141F67E88

// 0x00000001412BCFE0
void** sub_00000001412BCFE0(void* p1, void** pOut)
{
    sub_00000001412B9670(p1, pOut);
    pOut[0] = g_0000000141F67E80;
    pOut[1] = g_0000000141F67E88;
    return pOut;
}
