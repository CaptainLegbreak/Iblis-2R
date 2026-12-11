// Written by port/gen3.py from the disassembly.

void sub_0000000140D6D490(void* p1, void* p2);   // 0x0000000140D6D490
extern void* g_0000000141F64CE8;   // 0x0000000141F64CE8
extern void* g_0000000141F64CE0;   // 0x0000000141F64CE0

// 0x0000000140D6E160
void** sub_0000000140D6E160(void* p1, void** pOut)
{
    sub_0000000140D6D490(p1, pOut);
    pOut[0] = g_0000000141F64CE8;
    pOut[1] = g_0000000141F64CE0;
    return pOut;
}
