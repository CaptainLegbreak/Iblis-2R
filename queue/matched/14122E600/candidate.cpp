// Written by port/gen3.py from the disassembly.

void sub_000000014122BBD0(void* p1, void* p2);   // 0x000000014122BBD0
extern void* g_0000000141F672C8;   // 0x0000000141F672C8
extern void* g_0000000141F67310;   // 0x0000000141F67310

// 0x000000014122E600
void** sub_000000014122E600(void* p1, void** pOut)
{
    sub_000000014122BBD0(p1, pOut);
    pOut[0] = g_0000000141F672C8;
    pOut[1] = g_0000000141F67310;
    return pOut;
}
