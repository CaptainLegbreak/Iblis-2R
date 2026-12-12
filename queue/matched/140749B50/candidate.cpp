// Written by port/gen3.py from the disassembly.

void sub_0000000140748830(void* p1, void* p2);   // 0x0000000140748830
extern void* g_0000000141EF84F8;   // 0x0000000141EF84F8
extern void* g_0000000141EF84E8;   // 0x0000000141EF84E8

// 0x0000000140749B50
void** sub_0000000140749B50(void* p1, void** pOut)
{
    sub_0000000140748830(p1, pOut);
    pOut[0] = g_0000000141EF84F8;
    pOut[1] = g_0000000141EF84E8;
    return pOut;
}
