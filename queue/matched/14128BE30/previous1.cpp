// Written by port/gen3.py from the disassembly.

void sub_000000014128B130(void* p1, void* p2);   // 0x000000014128B130
extern void* g_0000000141F67AB8;   // 0x0000000141F67AB8
extern void* g_0000000141F67AE0;   // 0x0000000141F67AE0

// 0x000000014128BE30
void** sub_000000014128BE30(void* p1, void** pOut)
{
    sub_000000014128B130(p1, pOut);
    pOut[0] = g_0000000141F67AB8;
    pOut[1] = g_0000000141F67AE0;
    return pOut;
}
