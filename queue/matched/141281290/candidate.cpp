// Written by port/gen3.py from the disassembly.

void sub_000000014127C1E0(void* p1, void* p2);   // 0x000000014127C1E0
extern void* g_0000000141F679A0;   // 0x0000000141F679A0
extern void* g_0000000141F679D8;   // 0x0000000141F679D8

// 0x0000000141281290
void** sub_0000000141281290(void* p1, void** pOut)
{
    sub_000000014127C1E0(p1, pOut);
    pOut[0] = g_0000000141F679A0;
    pOut[1] = g_0000000141F679D8;
    return pOut;
}
