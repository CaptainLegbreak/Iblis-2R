// Written by port/gen3.py from the disassembly.

void sub_00000001412A6290(void* p1, void* p2);   // 0x00000001412A6290
extern void* g_0000000141F67CE8;   // 0x0000000141F67CE8
extern void* g_0000000141F67CF8;   // 0x0000000141F67CF8

// 0x00000001412A6A10
void** sub_00000001412A6A10(void* p1, void** pOut)
{
    sub_00000001412A6290(p1, pOut);
    pOut[0] = g_0000000141F67CE8;
    pOut[1] = g_0000000141F67CF8;
    return pOut;
}
