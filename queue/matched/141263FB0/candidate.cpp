// Written by port/gen3.py from the disassembly.

void sub_0000000141262CB0(void* p1, void* p2);   // 0x0000000141262CB0
extern void* g_0000000141F67790;   // 0x0000000141F67790
extern void* g_0000000141F67760;   // 0x0000000141F67760

// 0x0000000141263FB0
void** sub_0000000141263FB0(void* p1, void** pOut)
{
    sub_0000000141262CB0(p1, pOut);
    pOut[0] = g_0000000141F67790;
    pOut[1] = g_0000000141F67760;
    return pOut;
}
