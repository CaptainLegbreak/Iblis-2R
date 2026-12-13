// Accessor shape read from the disassembly.

void sub_000000014127C1E0(void* p1, void* p2);   // 0x000000014127C1E0
extern void* g_0000000141F679C8;   // 0x0000000141F679C8
extern void* g_0000000141F67948;   // 0x0000000141F67948

// 0x000000014127FC20
void** sub_000000014127FC20(void* p1, void** pOut)
{
    sub_000000014127C1E0(p1, pOut);
    pOut[0] = g_0000000141F679C8;
    pOut[1] = g_0000000141F67948;
    return pOut;
}
