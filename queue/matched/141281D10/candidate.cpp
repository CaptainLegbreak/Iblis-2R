// Written by port/gen3.py from the disassembly.

void sub_000000014127C1E0(void* p1, void* p2);   // 0x000000014127C1E0
extern void* g_0000000141F679C0;   // 0x0000000141F679C0
extern void* g_0000000141F679E8;   // 0x0000000141F679E8

// 0x0000000141281D10
void** sub_0000000141281D10(void* p1, void** pOut)
{
    sub_000000014127C1E0(p1, pOut);
    pOut[0] = g_0000000141F679C0;
    pOut[1] = g_0000000141F679E8;
    return pOut;
}
