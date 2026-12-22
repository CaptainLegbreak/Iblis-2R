// Written by port/gen3.py from the disassembly.

void sub_0000000140739D60(void* p1, void* p2);   // 0x0000000140739D60
extern void* g_0000000141EF83E8;   // 0x0000000141EF83E8
extern void* g_0000000141EF83D8;   // 0x0000000141EF83D8

// 0x000000014073AE10
void** sub_000000014073AE10(void* p1, void** pOut)
{
    sub_0000000140739D60(p1, pOut);
    pOut[0] = g_0000000141EF83E8;
    pOut[1] = g_0000000141EF83D8;
    return pOut;
}
