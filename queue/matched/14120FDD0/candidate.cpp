// Written by port/gen3.py from the disassembly.

void sub_000000014120CD70(void* p1, void* p2);   // 0x000000014120CD70
extern void* g_0000000141F67108;   // 0x0000000141F67108
extern void* g_0000000141F66FA8;   // 0x0000000141F66FA8

// 0x000000014120FDD0
void** sub_000000014120FDD0(void* p1, void** pOut)
{
    sub_000000014120CD70(p1, pOut);
    pOut[0] = g_0000000141F67108;
    pOut[1] = g_0000000141F66FA8;
    return pOut;
}
