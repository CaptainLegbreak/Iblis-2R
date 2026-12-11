// Written by port/gen3.py from the disassembly.

void sub_0000000140818A00(void* p1, void* p2);   // 0x0000000140818A00
extern void* g_0000000141EFC100;   // 0x0000000141EFC100
extern void* g_0000000141EFC128;   // 0x0000000141EFC128

// 0x000000014081BAC0
void** sub_000000014081BAC0(void* p1, void** pOut)
{
    sub_0000000140818A00(p1, pOut);
    pOut[0] = g_0000000141EFC100;
    pOut[1] = g_0000000141EFC128;
    return pOut;
}
