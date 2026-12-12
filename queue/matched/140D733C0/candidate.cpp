// Written by port/gen3.py from the disassembly.

void sub_0000000140D71440(void* p1, void* p2);   // 0x0000000140D71440
extern void* g_0000000141F64D58;   // 0x0000000141F64D58
extern void* g_0000000141F64D60;   // 0x0000000141F64D60

// 0x0000000140D733C0
void** sub_0000000140D733C0(void* p1, void** pOut)
{
    sub_0000000140D71440(p1, pOut);
    pOut[0] = g_0000000141F64D58;
    pOut[1] = g_0000000141F64D60;
    return pOut;
}
