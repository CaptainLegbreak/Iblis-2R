// Written by port/gen3.py from the disassembly.

void sub_00000001411D0510(void* p1, void* p2);   // 0x00000001411D0510
extern void* g_0000000141F66AC0;   // 0x0000000141F66AC0
extern void* g_0000000141F66A88;   // 0x0000000141F66A88

// 0x00000001411D21C0
void** sub_00000001411D21C0(void* p1, void** pOut)
{
    sub_00000001411D0510(p1, pOut);
    pOut[0] = g_0000000141F66AC0;
    pOut[1] = g_0000000141F66A88;
    return pOut;
}
