// Written by port/gen3.py from the disassembly.

void sub_0000000140D6B4B0(void* p1, void* p2);   // 0x0000000140D6B4B0
extern void* g_0000000141F64CB0;   // 0x0000000141F64CB0
extern void* g_0000000141F64CC0;   // 0x0000000141F64CC0

// 0x0000000140D6C180
void** sub_0000000140D6C180(void* p1, void** pOut)
{
    sub_0000000140D6B4B0(p1, pOut);
    pOut[0] = g_0000000141F64CB0;
    pOut[1] = g_0000000141F64CC0;
    return pOut;
}
