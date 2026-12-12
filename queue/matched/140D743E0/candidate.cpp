// Written by port/gen3.py from the disassembly.

void sub_0000000140D73820(void* p1, void* p2);   // 0x0000000140D73820
extern void* g_0000000141F64D70;   // 0x0000000141F64D70
extern void* g_0000000141F64D68;   // 0x0000000141F64D68

// 0x0000000140D743E0
void** sub_0000000140D743E0(void* p1, void** pOut)
{
    sub_0000000140D73820(p1, pOut);
    pOut[0] = g_0000000141F64D70;
    pOut[1] = g_0000000141F64D68;
    return pOut;
}
