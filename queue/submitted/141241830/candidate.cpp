// Written by port/gen3.py from the disassembly.

void sub_000000014123BF00(void* p1, void* p2);   // 0x000000014123BF00
extern void* g_0000000141F67438;   // 0x0000000141F67438
extern void* g_0000000141F67368;   // 0x0000000141F67368

// 0x0000000141241830
void** sub_0000000141241830(void* p1, void** pOut)
{
    sub_000000014123BF00(p1, pOut);
    pOut[0] = g_0000000141F67438;
    pOut[1] = g_0000000141F67368;
    return pOut;
}
