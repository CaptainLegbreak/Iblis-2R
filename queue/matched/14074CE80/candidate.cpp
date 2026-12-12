// Written by port/gen3.py from the disassembly.

void sub_000000014074C2B0(void* p1, void* p2);   // 0x000000014074C2B0
extern void* g_0000000141EF8528;   // 0x0000000141EF8528
extern void* g_0000000141EF8518;   // 0x0000000141EF8518

// 0x000000014074CE80
void** sub_000000014074CE80(void* p1, void** pOut)
{
    sub_000000014074C2B0(p1, pOut);
    pOut[0] = g_0000000141EF8528;
    pOut[1] = g_0000000141EF8518;
    return pOut;
}
