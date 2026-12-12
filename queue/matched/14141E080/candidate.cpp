// Written by port/gen3.py from the disassembly.

void sub_000000014141C460(void* p1, void* p2);   // 0x000000014141C460
extern void* g_0000000141F68400;   // 0x0000000141F68400
extern void* g_0000000141F68410;   // 0x0000000141F68410

// 0x000000014141E080
void** sub_000000014141E080(void* p1, void** pOut)
{
    sub_000000014141C460(p1, pOut);
    pOut[0] = g_0000000141F68400;
    pOut[1] = g_0000000141F68410;
    return pOut;
}
