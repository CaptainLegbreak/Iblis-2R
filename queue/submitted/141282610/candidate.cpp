// Written by port/gen3.py from the disassembly.

void sub_000000014127C1E0(void* p1, void* p2);   // 0x000000014127C1E0
extern void* g_0000000141F67960;   // 0x0000000141F67960
extern void* g_0000000141F679F0;   // 0x0000000141F679F0

// 0x0000000141282610
void** sub_0000000141282610(void* p1, void** pOut)
{
    sub_000000014127C1E0(p1, pOut);
    pOut[0] = g_0000000141F67960;
    pOut[1] = g_0000000141F679F0;
    return pOut;
}
