// Written by port/gen3.py from the disassembly.

void sub_0000000140D759B0(void* p1, void* p2);   // 0x0000000140D759B0
extern void* g_0000000141F64DA0;   // 0x0000000141F64DA0
extern void* g_0000000141F64DA8;   // 0x0000000141F64DA8

// 0x0000000140D78240
void** sub_0000000140D78240(void* p1, void** pOut)
{
    sub_0000000140D759B0(p1, pOut);
    pOut[0] = g_0000000141F64DA0;
    pOut[1] = g_0000000141F64DA8;
    return pOut;
}
