// Written by port/gen3.py from the disassembly.

void sub_000000014122BBD0(void* p1, void* p2);   // 0x000000014122BBD0
extern void* g_0000000141F672B8;   // 0x0000000141F672B8
extern void* g_0000000141F67308;   // 0x0000000141F67308

// 0x000000014122D0D0
void** sub_000000014122D0D0(void* p1, void** pOut)
{
    sub_000000014122BBD0(p1, pOut);
    pOut[0] = g_0000000141F672B8;
    pOut[1] = g_0000000141F67308;
    return pOut;
}
