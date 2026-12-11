// Written by port/gen3.py from the disassembly.

void sub_000000014128EA00(void* p1, void* p2);   // 0x000000014128EA00
extern void* g_0000000141F67B38;   // 0x0000000141F67B38
extern void* g_0000000141F67B00;   // 0x0000000141F67B00

// 0x0000000141291200
void** sub_0000000141291200(void* p1, void** pOut)
{
    sub_000000014128EA00(p1, pOut);
    pOut[0] = g_0000000141F67B38;
    pOut[1] = g_0000000141F67B00;
    return pOut;
}
