// Written by port/gen3.py from the disassembly.

void sub_0000000141297970(void* p1, void* p2);   // 0x0000000141297970
extern void* g_0000000141F67C20;   // 0x0000000141F67C20
extern void* g_0000000141F67BB8;   // 0x0000000141F67BB8

// 0x000000014129E120
void** sub_000000014129E120(void* p1, void** pOut)
{
    sub_0000000141297970(p1, pOut);
    pOut[0] = g_0000000141F67C20;
    pOut[1] = g_0000000141F67BB8;
    return pOut;
}
