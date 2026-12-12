// Written by port/gen3.py from the disassembly.

void sub_00000001412BD420(void* p1, void* p2);   // 0x00000001412BD420
extern void* g_0000000141F67E98;   // 0x0000000141F67E98
extern void* g_0000000141F67EB8;   // 0x0000000141F67EB8

// 0x00000001412BE8F0
void** sub_00000001412BE8F0(void* p1, void** pOut)
{
    sub_00000001412BD420(p1, pOut);
    pOut[0] = g_0000000141F67E98;
    pOut[1] = g_0000000141F67EB8;
    return pOut;
}
