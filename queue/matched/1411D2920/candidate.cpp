// Written by port/gen3.py from the disassembly.

void sub_00000001411D0510(void* p1, void* p2);   // 0x00000001411D0510
extern void* g_0000000141F66B38;   // 0x0000000141F66B38
extern void* g_0000000141F66AD0;   // 0x0000000141F66AD0

// 0x00000001411D2920
void** sub_00000001411D2920(void* p1, void** pOut)
{
    sub_00000001411D0510(p1, pOut);
    pOut[0] = g_0000000141F66B38;
    pOut[1] = g_0000000141F66AD0;
    return pOut;
}
