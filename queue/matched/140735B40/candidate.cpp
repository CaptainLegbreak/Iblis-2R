// Written by port/gen3.py from the disassembly.

void sub_0000000140732E50(void* p1, void* p2);   // 0x0000000140732E50
extern void* g_0000000141EF8388;   // 0x0000000141EF8388
extern void* g_0000000141EF8390;   // 0x0000000141EF8390

// 0x0000000140735B40
void** sub_0000000140735B40(void* p1, void** pOut)
{
    sub_0000000140732E50(p1, pOut);
    pOut[0] = g_0000000141EF8388;
    pOut[1] = g_0000000141EF8390;
    return pOut;
}
