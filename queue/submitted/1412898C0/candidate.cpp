// Written by port/gen3.py from the disassembly.

void sub_0000000141288300(void* p1, void* p2);   // 0x0000000141288300
extern void* g_0000000141F67AA8;   // 0x0000000141F67AA8
extern void* g_0000000141F67A88;   // 0x0000000141F67A88

// 0x00000001412898C0
void** sub_00000001412898C0(void* p1, void** pOut)
{
    sub_0000000141288300(p1, pOut);
    pOut[0] = g_0000000141F67AA8;
    pOut[1] = g_0000000141F67A88;
    return pOut;
}
