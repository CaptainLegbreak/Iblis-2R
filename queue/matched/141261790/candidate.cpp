// Written by port/gen3.py from the disassembly.

void sub_000000014125EF40(void* p1, void* p2);   // 0x000000014125EF40
extern void* g_0000000141F67708;   // 0x0000000141F67708
extern void* g_0000000141F67720;   // 0x0000000141F67720

// 0x0000000141261790
void** sub_0000000141261790(void* p1, void** pOut)
{
    sub_000000014125EF40(p1, pOut);
    pOut[0] = g_0000000141F67708;
    pOut[1] = g_0000000141F67720;
    return pOut;
}
