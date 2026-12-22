// Written by port/gen3.py from the disassembly.

void sub_00000001412A6CB0(void* p1, void* p2);   // 0x00000001412A6CB0
extern void* g_0000000141F67D00;   // 0x0000000141F67D00
extern void* g_0000000141F67D08;   // 0x0000000141F67D08

// 0x00000001412A7D60
void** sub_00000001412A7D60(void* p1, void** pOut)
{
    sub_00000001412A6CB0(p1, pOut);
    pOut[0] = g_0000000141F67D00;
    pOut[1] = g_0000000141F67D08;
    return pOut;
}
