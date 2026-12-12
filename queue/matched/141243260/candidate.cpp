// Written by port/gen3.py from the disassembly.

void sub_000000014123BF00(void* p1, void* p2);   // 0x000000014123BF00
extern void* g_0000000141F67488;   // 0x0000000141F67488
extern void* g_0000000141F67418;   // 0x0000000141F67418

// 0x0000000141243260
void** sub_0000000141243260(void* p1, void** pOut)
{
    sub_000000014123BF00(p1, pOut);
    pOut[0] = g_0000000141F67488;
    pOut[1] = g_0000000141F67418;
    return pOut;
}
