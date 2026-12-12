// Written by port/gen3.py from the disassembly.

void sub_000000014120CD70(void* p1, void* p2);   // 0x000000014120CD70
extern void* g_0000000141F67070;   // 0x0000000141F67070
extern void* g_0000000141F670E0;   // 0x0000000141F670E0

// 0x0000000141216E10
void** sub_0000000141216E10(void* p1, void** pOut)
{
    sub_000000014120CD70(p1, pOut);
    pOut[0] = g_0000000141F67070;
    pOut[1] = g_0000000141F670E0;
    return pOut;
}
