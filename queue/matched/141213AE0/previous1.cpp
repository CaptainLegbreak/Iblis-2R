// Written by port/gen3.py from the disassembly.

void sub_000000014120CD70(void* p1, void* p2);   // 0x000000014120CD70
extern void* g_0000000141F67148;   // 0x0000000141F67148
extern void* g_0000000141F67110;   // 0x0000000141F67110

// 0x0000000141213AE0
void** sub_0000000141213AE0(void* p1, void** pOut)
{
    sub_000000014120CD70(p1, pOut);
    pOut[0] = g_0000000141F67148;
    pOut[1] = g_0000000141F67110;
    return pOut;
}
