// Accessor shape read from the disassembly.

void sub_000000014127C1E0(void* p1, void* p2);   // 0x000000014127C1E0
extern void* g_0000000141F679A8;   // 0x0000000141F679A8
extern void* g_0000000141F679B8;   // 0x0000000141F679B8

// 0x000000014127F9D0
void** sub_000000014127F9D0(void* p1, void** pOut)
{
    sub_000000014127C1E0(p1, pOut);
    pOut[0] = g_0000000141F679A8;
    pOut[1] = g_0000000141F679B8;
    return pOut;
}
