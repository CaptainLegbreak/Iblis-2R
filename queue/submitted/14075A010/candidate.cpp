// Written by port/gen3.py from the disassembly.

void sub_0000000140759160(void* p1, void* p2);   // 0x0000000140759160
extern void* g_0000000141EF8640;   // 0x0000000141EF8640
extern void* g_0000000141EF8620;   // 0x0000000141EF8620

// 0x000000014075A010
void** sub_000000014075A010(void* p1, void** pOut)
{
    sub_0000000140759160(p1, pOut);
    pOut[0] = g_0000000141EF8640;
    pOut[1] = g_0000000141EF8620;
    return pOut;
}
