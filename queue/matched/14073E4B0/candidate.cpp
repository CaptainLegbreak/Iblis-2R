// Written by port/gen3.py from the disassembly.

void sub_000000014073D2E0(void* p1, void* p2);   // 0x000000014073D2E0
extern void* g_0000000141EF8420;   // 0x0000000141EF8420
extern void* g_0000000141EF8428;   // 0x0000000141EF8428

// 0x000000014073E4B0
void** sub_000000014073E4B0(void* p1, void** pOut)
{
    sub_000000014073D2E0(p1, pOut);
    pOut[0] = g_0000000141EF8420;
    pOut[1] = g_0000000141EF8428;
    return pOut;
}
