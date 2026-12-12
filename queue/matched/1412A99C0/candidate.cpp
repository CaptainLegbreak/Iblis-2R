// Written by port/gen3.py from the disassembly.

void sub_00000001412A8480(void* p1, void* p2);   // 0x00000001412A8480
extern void* g_0000000141F67D30;   // 0x0000000141F67D30
extern void* g_0000000141F67D40;   // 0x0000000141F67D40

// 0x00000001412A99C0
void** sub_00000001412A99C0(void* p1, void** pOut)
{
    sub_00000001412A8480(p1, pOut);
    pOut[0] = g_0000000141F67D30;
    pOut[1] = g_0000000141F67D40;
    return pOut;
}
