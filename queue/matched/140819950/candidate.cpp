// Written by port/gen3.py from the disassembly.

void sub_0000000140818A00(void* p1, void* p2);   // 0x0000000140818A00
extern void* g_0000000141EFC118;   // 0x0000000141EFC118
extern void* g_0000000141EFC130;   // 0x0000000141EFC130

// 0x0000000140819950
void** sub_0000000140819950(void* p1, void** pOut)
{
    sub_0000000140818A00(p1, pOut);
    pOut[0] = g_0000000141EFC118;
    pOut[1] = g_0000000141EFC130;
    return pOut;
}
