// Written by port/gen3.py from the disassembly.

void sub_0000000141297970(void* p1, void* p2);   // 0x0000000141297970
extern void* g_0000000141F67C38;   // 0x0000000141F67C38
extern void* g_0000000141F67BC8;   // 0x0000000141F67BC8

// 0x000000014129E9B0
void** sub_000000014129E9B0(void* p1, void** pOut)
{
    sub_0000000141297970(p1, pOut);
    pOut[0] = g_0000000141F67C38;
    pOut[1] = g_0000000141F67BC8;
    return pOut;
}
