// Written by port/gen3.py from the disassembly.

void sub_0000000141288300(void* p1, void* p2);   // 0x0000000141288300
extern void* g_0000000141F67A80;   // 0x0000000141F67A80
extern void* g_0000000141F67AA0;   // 0x0000000141F67AA0

// 0x000000014128A950
void** sub_000000014128A950(void* p1, void** pOut)
{
    sub_0000000141288300(p1, pOut);
    pOut[0] = g_0000000141F67A80;
    pOut[1] = g_0000000141F67AA0;
    return pOut;
}
