// Written by port/gen3.py from the disassembly.

void sub_0000000140D7D8B0(void* p1, void* p2);   // 0x0000000140D7D8B0
extern void* g_0000000141F64E00;   // 0x0000000141F64E00
extern void* g_0000000141F64DF0;   // 0x0000000141F64DF0

// 0x0000000140D7EBC0
void** sub_0000000140D7EBC0(void* p1, void** pOut)
{
    sub_0000000140D7D8B0(p1, pOut);
    pOut[0] = g_0000000141F64E00;
    pOut[1] = g_0000000141F64DF0;
    return pOut;
}
