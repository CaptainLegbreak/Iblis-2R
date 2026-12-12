// Written by port/gen3.py from the disassembly.

void sub_0000000140737DC0(void* p1, void* p2);   // 0x0000000140737DC0
extern void* g_0000000141EF83D0;   // 0x0000000141EF83D0
extern void* g_0000000141EF83B0;   // 0x0000000141EF83B0

// 0x0000000140739AD0
void** sub_0000000140739AD0(void* p1, void** pOut)
{
    sub_0000000140737DC0(p1, pOut);
    pOut[0] = g_0000000141EF83D0;
    pOut[1] = g_0000000141EF83B0;
    return pOut;
}
