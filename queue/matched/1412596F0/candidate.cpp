// Written by port/gen3.py from the disassembly.

void sub_0000000141258000(void* p1, void* p2);   // 0x0000000141258000
extern void* g_0000000141F67668;   // 0x0000000141F67668
extern void* g_0000000141F67650;   // 0x0000000141F67650

// 0x00000001412596F0
void** sub_00000001412596F0(void* p1, void** pOut)
{
    sub_0000000141258000(p1, pOut);
    pOut[0] = g_0000000141F67668;
    pOut[1] = g_0000000141F67650;
    return pOut;
}
