// Written by port/gen3.py from the disassembly.

void sub_000000014141C460(void* p1, void* p2);   // 0x000000014141C460
extern void* g_0000000141F68430;   // 0x0000000141F68430
extern void* g_0000000141F68418;   // 0x0000000141F68418

// 0x000000014141E440
void** sub_000000014141E440(void* p1, void** pOut)
{
    sub_000000014141C460(p1, pOut);
    pOut[0] = g_0000000141F68430;
    pOut[1] = g_0000000141F68418;
    return pOut;
}
