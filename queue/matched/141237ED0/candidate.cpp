// Written by port/gen3.py from the disassembly.

void sub_0000000141236600(void* p1, void* p2);   // 0x0000000141236600
extern void* g_0000000141F67340;   // 0x0000000141F67340
extern void* g_0000000141F67350;   // 0x0000000141F67350

// 0x0000000141237ED0
void** sub_0000000141237ED0(void* p1, void** pOut)
{
    sub_0000000141236600(p1, pOut);
    pOut[0] = g_0000000141F67340;
    pOut[1] = g_0000000141F67350;
    return pOut;
}
