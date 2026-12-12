// Written by port/gen3.py from the disassembly.

void sub_000000014127C1E0(void* p1, void* p2);   // 0x000000014127C1E0
extern void* g_0000000141F679D0;   // 0x0000000141F679D0
extern void* g_0000000141F67990;   // 0x0000000141F67990

// 0x0000000141280AE0
void** sub_0000000141280AE0(void* p1, void** pOut)
{
    sub_000000014127C1E0(p1, pOut);
    pOut[0] = g_0000000141F679D0;
    pOut[1] = g_0000000141F67990;
    return pOut;
}
