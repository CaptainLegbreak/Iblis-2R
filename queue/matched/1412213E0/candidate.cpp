// Written by port/gen3.py from the disassembly.

void sub_000000014121CF70(void* p1, void* p2);   // 0x000000014121CF70
extern void* g_0000000141F67178;   // 0x0000000141F67178
extern void* g_0000000141F671D0;   // 0x0000000141F671D0

// 0x00000001412213E0
void** sub_00000001412213E0(void* p1, void** pOut)
{
    sub_000000014121CF70(p1, pOut);
    pOut[0] = g_0000000141F67178;
    pOut[1] = g_0000000141F671D0;
    return pOut;
}
