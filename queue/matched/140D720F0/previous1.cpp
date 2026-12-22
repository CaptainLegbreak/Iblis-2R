// Written by port/gen3.py from the disassembly.

void sub_0000000140D71440(void* p1, void* p2);   // 0x0000000140D71440
extern void* g_0000000141F64D40;   // 0x0000000141F64D40
extern void* g_0000000141F64D48;   // 0x0000000141F64D48

// 0x0000000140D720F0
void** sub_0000000140D720F0(void* p1, void** pOut)
{
    sub_0000000140D71440(p1, pOut);
    pOut[0] = g_0000000141F64D40;
    pOut[1] = g_0000000141F64D48;
    return pOut;
}
