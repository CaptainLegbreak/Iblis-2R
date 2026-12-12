// Written by port/gen3.py from the disassembly.

void sub_0000000140759160(void* p1, void* p2);   // 0x0000000140759160
extern void* g_0000000141EF8638;   // 0x0000000141EF8638
extern void* g_0000000141EF8628;   // 0x0000000141EF8628

// 0x000000014075AA00
void** sub_000000014075AA00(void* p1, void** pOut)
{
    sub_0000000140759160(p1, pOut);
    pOut[0] = g_0000000141EF8638;
    pOut[1] = g_0000000141EF8628;
    return pOut;
}
