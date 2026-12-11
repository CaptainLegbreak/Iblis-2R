// Written by port/gen3.py from the disassembly.

void sub_0000000140D785B0(void* p1, void* p2);   // 0x0000000140D785B0
extern void* g_0000000141F64DB0;   // 0x0000000141F64DB0
extern void* g_0000000141F64DB8;   // 0x0000000141F64DB8

// 0x0000000140D79850
void** sub_0000000140D79850(void* p1, void** pOut)
{
    sub_0000000140D785B0(p1, pOut);
    pOut[0] = g_0000000141F64DB0;
    pOut[1] = g_0000000141F64DB8;
    return pOut;
}
