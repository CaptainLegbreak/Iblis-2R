// Written by port/gen3.py from the disassembly.

void sub_000000014073C300(void* p1, void* p2);   // 0x000000014073C300
extern void* g_0000000141EF8408;   // 0x0000000141EF8408
extern void* g_0000000141EF8418;   // 0x0000000141EF8418

// 0x000000014073D050
void** sub_000000014073D050(void* p1, void** pOut)
{
    sub_000000014073C300(p1, pOut);
    pOut[0] = g_0000000141EF8408;
    pOut[1] = g_0000000141EF8418;
    return pOut;
}
