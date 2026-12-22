// Written by port/gen3.py from the disassembly.

void sub_0000000140D74670(void* p1, void* p2);   // 0x0000000140D74670
extern void* g_0000000141F64D80;   // 0x0000000141F64D80
extern void* g_0000000141F64D90;   // 0x0000000141F64D90

// 0x0000000140D75720
void** sub_0000000140D75720(void* p1, void** pOut)
{
    sub_0000000140D74670(p1, pOut);
    pOut[0] = g_0000000141F64D80;
    pOut[1] = g_0000000141F64D90;
    return pOut;
}
