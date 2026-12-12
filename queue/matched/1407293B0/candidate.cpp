// Written by port/gen3.py from the disassembly.

void sub_0000000140727F90(void* p1, void* p2);   // 0x0000000140727F90
extern void* g_0000000141EF82D0;   // 0x0000000141EF82D0
extern void* g_0000000141EF82C0;   // 0x0000000141EF82C0

// 0x00000001407293B0
void** sub_00000001407293B0(void* p1, void** pOut)
{
    sub_0000000140727F90(p1, pOut);
    pOut[0] = g_0000000141EF82D0;
    pOut[1] = g_0000000141EF82C0;
    return pOut;
}
