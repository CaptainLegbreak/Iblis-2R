// Written by port/gen3.py from the disassembly.

void sub_0000000141258000(void* p1, void* p2);   // 0x0000000141258000
extern void* g_0000000141F67640;   // 0x0000000141F67640
extern void* g_0000000141F67658;   // 0x0000000141F67658

// 0x000000014125CA40
void** sub_000000014125CA40(void* p1, void** pOut)
{
    sub_0000000141258000(p1, pOut);
    pOut[0] = g_0000000141F67640;
    pOut[1] = g_0000000141F67658;
    return pOut;
}
