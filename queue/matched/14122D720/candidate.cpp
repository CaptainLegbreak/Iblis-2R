// Written by port/gen3.py from the disassembly.

void sub_000000014122BBD0(void* p1, void* p2);   // 0x000000014122BBD0
extern void* g_0000000141F67320;   // 0x0000000141F67320
extern void* g_0000000141F672D8;   // 0x0000000141F672D8

// 0x000000014122D720
void** sub_000000014122D720(void* p1, void** pOut)
{
    sub_000000014122BBD0(p1, pOut);
    pOut[0] = g_0000000141F67320;
    pOut[1] = g_0000000141F672D8;
    return pOut;
}
