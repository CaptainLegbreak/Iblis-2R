// Written by port/gen3.py from the disassembly.

void sub_000000014128B130(void* p1, void* p2);   // 0x000000014128B130
extern void* g_0000000141F67AC0;   // 0x0000000141F67AC0
extern void* g_0000000141F67AC8;   // 0x0000000141F67AC8

// 0x000000014128D000
void** sub_000000014128D000(void* p1, void** pOut)
{
    sub_000000014128B130(p1, pOut);
    pOut[0] = g_0000000141F67AC0;
    pOut[1] = g_0000000141F67AC8;
    return pOut;
}
