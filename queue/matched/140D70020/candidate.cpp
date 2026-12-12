// Written by port/gen3.py from the disassembly.

void sub_0000000140D6F350(void* p1, void* p2);   // 0x0000000140D6F350
extern void* g_0000000141F64D18;   // 0x0000000141F64D18
extern void* g_0000000141F64D20;   // 0x0000000141F64D20

// 0x0000000140D70020
void** sub_0000000140D70020(void* p1, void** pOut)
{
    sub_0000000140D6F350(p1, pOut);
    pOut[0] = g_0000000141F64D18;
    pOut[1] = g_0000000141F64D20;
    return pOut;
}
