// Written by port/gen3.py from the disassembly.

void sub_0000000140725B20(void* p1, void* p2);   // 0x0000000140725B20
extern void* g_0000000141EF82A8;   // 0x0000000141EF82A8
extern void* g_0000000141EF82B8;   // 0x0000000141EF82B8

// 0x0000000140726780
void** sub_0000000140726780(void* p1, void** pOut)
{
    sub_0000000140725B20(p1, pOut);
    pOut[0] = g_0000000141EF82A8;
    pOut[1] = g_0000000141EF82B8;
    return pOut;
}
