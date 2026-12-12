// Written by port/gen3.py from the disassembly.

void sub_000000014128B130(void* p1, void* p2);   // 0x000000014128B130
extern void* g_0000000141F67AE8;   // 0x0000000141F67AE8
extern void* g_0000000141F67AD0;   // 0x0000000141F67AD0

// 0x000000014128C640
void** sub_000000014128C640(void* p1, void** pOut)
{
    sub_000000014128B130(p1, pOut);
    pOut[0] = g_0000000141F67AE8;
    pOut[1] = g_0000000141F67AD0;
    return pOut;
}
