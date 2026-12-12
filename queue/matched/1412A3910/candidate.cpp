// Written by port/gen3.py from the disassembly.

void sub_00000001412A0140(void* p1, void* p2);   // 0x00000001412A0140
extern void* g_0000000141F67C70;   // 0x0000000141F67C70
extern void* g_0000000141F67C58;   // 0x0000000141F67C58

// 0x00000001412A3910
void** sub_00000001412A3910(void* p1, void** pOut)
{
    sub_00000001412A0140(p1, pOut);
    pOut[0] = g_0000000141F67C70;
    pOut[1] = g_0000000141F67C58;
    return pOut;
}
