// Written by port/gen3.py from the disassembly.

void sub_0000000140818A00(void* p1, void* p2);   // 0x0000000140818A00
extern void* g_0000000141EFC140;   // 0x0000000141EFC140
extern void* g_0000000141EFC148;   // 0x0000000141EFC148

// 0x000000014081BDA0
void** sub_000000014081BDA0(void* p1, void** pOut)
{
    sub_0000000140818A00(p1, pOut);
    pOut[0] = g_0000000141EFC140;
    pOut[1] = g_0000000141EFC148;
    return pOut;
}
