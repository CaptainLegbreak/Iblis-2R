// Written by port/gen3.py from the disassembly.

void sub_0000000141288300(void* p1, void* p2);   // 0x0000000141288300
extern void* g_0000000141F67AB0;   // 0x0000000141F67AB0
extern void* g_0000000141F67A98;   // 0x0000000141F67A98

// 0x000000014128ABA0
void** sub_000000014128ABA0(void* p1, void** pOut)
{
    sub_0000000141288300(p1, pOut);
    pOut[0] = g_0000000141F67AB0;
    pOut[1] = g_0000000141F67A98;
    return pOut;
}
