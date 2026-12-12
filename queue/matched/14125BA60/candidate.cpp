// Written by port/gen3.py from the disassembly.

void sub_0000000141258000(void* p1, void* p2);   // 0x0000000141258000
extern void* g_0000000141F676A8;   // 0x0000000141F676A8
extern void* g_0000000141F676C8;   // 0x0000000141F676C8

// 0x000000014125BA60
void** sub_000000014125BA60(void* p1, void** pOut)
{
    sub_0000000141258000(p1, pOut);
    pOut[0] = g_0000000141F676A8;
    pOut[1] = g_0000000141F676C8;
    return pOut;
}
