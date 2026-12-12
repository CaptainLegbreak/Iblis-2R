// Written by port/gen3.py from the disassembly.

void sub_00000001412A0140(void* p1, void* p2);   // 0x00000001412A0140
extern void* g_0000000141F67C90;   // 0x0000000141F67C90
extern void* g_0000000141F67C60;   // 0x0000000141F67C60

// 0x00000001412A2790
void** sub_00000001412A2790(void* p1, void** pOut)
{
    sub_00000001412A0140(p1, pOut);
    pOut[0] = g_0000000141F67C90;
    pOut[1] = g_0000000141F67C60;
    return pOut;
}
