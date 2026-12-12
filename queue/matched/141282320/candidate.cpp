// Written by port/gen3.py from the disassembly.

void sub_000000014127C1E0(void* p1, void* p2);   // 0x000000014127C1E0
extern void* g_0000000141F67A00;   // 0x0000000141F67A00
extern void* g_0000000141F67978;   // 0x0000000141F67978

// 0x0000000141282320
void** sub_0000000141282320(void* p1, void** pOut)
{
    sub_000000014127C1E0(p1, pOut);
    pOut[0] = g_0000000141F67A00;
    pOut[1] = g_0000000141F67978;
    return pOut;
}
