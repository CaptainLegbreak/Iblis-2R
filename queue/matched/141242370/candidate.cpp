// Written by port/gen3.py from the disassembly.

void sub_000000014123BF00(void* p1, void* p2);   // 0x000000014123BF00
extern void* g_0000000141F673D0;   // 0x0000000141F673D0
extern void* g_0000000141F67370;   // 0x0000000141F67370

// 0x0000000141242370
void** sub_0000000141242370(void* p1, void** pOut)
{
    sub_000000014123BF00(p1, pOut);
    pOut[0] = g_0000000141F673D0;
    pOut[1] = g_0000000141F67370;
    return pOut;
}
