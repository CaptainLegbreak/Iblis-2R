// Written by port/gen3.py from the disassembly.

void sub_0000000140D7AE60(void* p1, void* p2);   // 0x0000000140D7AE60
extern void* g_0000000141F64DE0;   // 0x0000000141F64DE0
extern void* g_0000000141F64DE8;   // 0x0000000141F64DE8

// 0x0000000140D7D620
void** sub_0000000140D7D620(void* p1, void** pOut)
{
    sub_0000000140D7AE60(p1, pOut);
    pOut[0] = g_0000000141F64DE0;
    pOut[1] = g_0000000141F64DE8;
    return pOut;
}
