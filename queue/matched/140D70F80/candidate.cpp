// Written by port/gen3.py from the disassembly.

void sub_0000000140D702B0(void* p1, void* p2);   // 0x0000000140D702B0
extern void* g_0000000141F64D38;   // 0x0000000141F64D38
extern void* g_0000000141F64D28;   // 0x0000000141F64D28

// 0x0000000140D70F80
void** sub_0000000140D70F80(void* p1, void** pOut)
{
    sub_0000000140D702B0(p1, pOut);
    pOut[0] = g_0000000141F64D38;
    pOut[1] = g_0000000141F64D28;
    return pOut;
}
