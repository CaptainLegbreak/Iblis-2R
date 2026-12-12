// Written by port/gen3.py from the disassembly.

void sub_000000014123BF00(void* p1, void* p2);   // 0x000000014123BF00
extern void* g_0000000141F67408;   // 0x0000000141F67408
extern void* g_0000000141F67450;   // 0x0000000141F67450

// 0x000000014123E840
void** sub_000000014123E840(void* p1, void** pOut)
{
    sub_000000014123BF00(p1, pOut);
    pOut[0] = g_0000000141F67408;
    pOut[1] = g_0000000141F67450;
    return pOut;
}
