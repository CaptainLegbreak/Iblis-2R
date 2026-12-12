// Written by port/gen3.py from the disassembly.

void sub_0000000141297970(void* p1, void* p2);   // 0x0000000141297970
extern void* g_0000000141F67BF8;   // 0x0000000141F67BF8
extern void* g_0000000141F67C08;   // 0x0000000141F67C08

// 0x000000014129C790
void** sub_000000014129C790(void* p1, void** pOut)
{
    sub_0000000141297970(p1, pOut);
    pOut[0] = g_0000000141F67BF8;
    pOut[1] = g_0000000141F67C08;
    return pOut;
}
