// Written by port/gen3.py from the disassembly.

void sub_0000000141258000(void* p1, void* p2);   // 0x0000000141258000
extern void* g_0000000141F67678;   // 0x0000000141F67678
extern void* g_0000000141F67670;   // 0x0000000141F67670

// 0x000000014125B330
void** sub_000000014125B330(void* p1, void** pOut)
{
    sub_0000000141258000(p1, pOut);
    pOut[0] = g_0000000141F67678;
    pOut[1] = g_0000000141F67670;
    return pOut;
}
