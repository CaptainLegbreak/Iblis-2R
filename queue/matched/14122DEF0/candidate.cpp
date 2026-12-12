// Written by port/gen3.py from the disassembly.

void sub_000000014122BBD0(void* p1, void* p2);   // 0x000000014122BBD0
extern void* g_0000000141F672E0;   // 0x0000000141F672E0
extern void* g_0000000141F672F8;   // 0x0000000141F672F8

// 0x000000014122DEF0
void** sub_000000014122DEF0(void* p1, void** pOut)
{
    sub_000000014122BBD0(p1, pOut);
    pOut[0] = g_0000000141F672E0;
    pOut[1] = g_0000000141F672F8;
    return pOut;
}
