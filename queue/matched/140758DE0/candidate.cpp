// Written by port/gen3.py from the disassembly.

void sub_0000000140758010(void* p1, void* p2);   // 0x0000000140758010
extern void* g_0000000141EF8608;   // 0x0000000141EF8608
extern void* g_0000000141EF8610;   // 0x0000000141EF8610

// 0x0000000140758DE0
void** sub_0000000140758DE0(void* p1, void** pOut)
{
    sub_0000000140758010(p1, pOut);
    pOut[0] = g_0000000141EF8608;
    pOut[1] = g_0000000141EF8610;
    return pOut;
}
