// Written by port/gen3.py from the disassembly.

void sub_00000001412B9670(void* p1, void* p2);   // 0x00000001412B9670
extern void* g_0000000141F67E30;   // 0x0000000141F67E30
extern void* g_0000000141F67E60;   // 0x0000000141F67E60

// 0x00000001412BBDE0
void** sub_00000001412BBDE0(void* p1, void** pOut)
{
    sub_00000001412B9670(p1, pOut);
    pOut[0] = g_0000000141F67E30;
    pOut[1] = g_0000000141F67E60;
    return pOut;
}
