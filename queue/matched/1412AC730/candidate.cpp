// Written by port/gen3.py from the disassembly.

void sub_00000001412ABBA0(void* p1, void* p2);   // 0x00000001412ABBA0
extern void* g_0000000141F67D68;   // 0x0000000141F67D68
extern void* g_0000000141F67D70;   // 0x0000000141F67D70

// 0x00000001412AC730
void** sub_00000001412AC730(void* p1, void** pOut)
{
    sub_00000001412ABBA0(p1, pOut);
    pOut[0] = g_0000000141F67D68;
    pOut[1] = g_0000000141F67D70;
    return pOut;
}
