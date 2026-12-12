// Written by port/gen3.py from the disassembly.

void sub_000000014127C1E0(void* p1, void* p2);   // 0x000000014127C1E0
extern void* g_0000000141F67968;   // 0x0000000141F67968
extern void* g_0000000141F67970;   // 0x0000000141F67970

// 0x000000014127D3B0
void** sub_000000014127D3B0(void* p1, void** pOut)
{
    sub_000000014127C1E0(p1, pOut);
    pOut[0] = g_0000000141F67968;
    pOut[1] = g_0000000141F67970;
    return pOut;
}
