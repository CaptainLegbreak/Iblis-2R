// Written by port/gen3.py from the disassembly.

void sub_000000014123BF00(void* p1, void* p2);   // 0x000000014123BF00
extern void* g_0000000141F67420;   // 0x0000000141F67420
extern void* g_0000000141F673C0;   // 0x0000000141F673C0

// 0x00000001412407F0
void** sub_00000001412407F0(void* p1, void** pOut)
{
    sub_000000014123BF00(p1, pOut);
    pOut[0] = g_0000000141F67420;
    pOut[1] = g_0000000141F673C0;
    return pOut;
}
