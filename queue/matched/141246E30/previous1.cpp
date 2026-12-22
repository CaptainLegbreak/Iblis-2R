// Written by port/gen3.py from the disassembly.

void sub_0000000141244FB0(void* p1, void* p2);   // 0x0000000141244FB0
extern void* g_0000000141F674A0;   // 0x0000000141F674A0
extern void* g_0000000141F67508;   // 0x0000000141F67508

// 0x0000000141246E30
void** sub_0000000141246E30(void* p1, void** pOut)
{
    sub_0000000141244FB0(p1, pOut);
    pOut[0] = g_0000000141F674A0;
    pOut[1] = g_0000000141F67508;
    return pOut;
}
