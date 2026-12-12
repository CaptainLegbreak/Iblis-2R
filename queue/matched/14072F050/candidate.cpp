// Written by port/gen3.py from the disassembly.

void sub_000000014072CE50(void* p1, void* p2);   // 0x000000014072CE50
extern void* g_0000000141EF8338;   // 0x0000000141EF8338
extern void* g_0000000141EF8328;   // 0x0000000141EF8328

// 0x000000014072F050
void** sub_000000014072F050(void* p1, void** pOut)
{
    sub_000000014072CE50(p1, pOut);
    pOut[0] = g_0000000141EF8338;
    pOut[1] = g_0000000141EF8328;
    return pOut;
}
