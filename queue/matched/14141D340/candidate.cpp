// Accessor shape read from the disassembly.

void sub_000000014141C460(void* p1, void* p2);   // 0x000000014141C460
extern void* g_0000000141F68438;   // 0x0000000141F68438
extern void* g_0000000141F68428;   // 0x0000000141F68428

// 0x000000014141D340
void** sub_000000014141D340(void* p1, void** pOut)
{
    sub_000000014141C460(p1, pOut);
    pOut[0] = g_0000000141F68438;
    pOut[1] = g_0000000141F68428;
    return pOut;
}
