// Written by port/gen3.py from the disassembly.

void sub_000000014073E8F0(void* p1, void* p2);   // 0x000000014073E8F0
extern void* g_0000000141EF8458;   // 0x0000000141EF8458
extern void* g_0000000141EF8450;   // 0x0000000141EF8450

// 0x00000001407412B0
void** sub_00000001407412B0(void* p1, void** pOut)
{
    sub_000000014073E8F0(p1, pOut);
    pOut[0] = g_0000000141EF8458;
    pOut[1] = g_0000000141EF8450;
    return pOut;
}
