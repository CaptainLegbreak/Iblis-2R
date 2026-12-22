// Written by port/gen3.py from the disassembly.

void sub_000000014122BBD0(void* p1, void* p2);   // 0x000000014122BBD0
extern void* g_0000000141F672F0;   // 0x0000000141F672F0
extern void* g_0000000141F67300;   // 0x0000000141F67300

// 0x000000014122D320
void** sub_000000014122D320(void* p1, void** pOut)
{
    sub_000000014122BBD0(p1, pOut);
    pOut[0] = g_0000000141F672F0;
    pOut[1] = g_0000000141F67300;
    return pOut;
}
