// Written by port/gen3.py from the disassembly.

void sub_0000000140D6E3F0(void* p1, void* p2);   // 0x0000000140D6E3F0
extern void* g_0000000141F64D00;   // 0x0000000141F64D00
extern void* g_0000000141F64D08;   // 0x0000000141F64D08

// 0x0000000140D6F0C0
void** sub_0000000140D6F0C0(void* p1, void** pOut)
{
    sub_0000000140D6E3F0(p1, pOut);
    pOut[0] = g_0000000141F64D00;
    pOut[1] = g_0000000141F64D08;
    return pOut;
}
