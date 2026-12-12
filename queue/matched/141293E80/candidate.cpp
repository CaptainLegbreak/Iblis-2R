// Written by port/gen3.py from the disassembly.

void sub_000000014128EA00(void* p1, void* p2);   // 0x000000014128EA00
extern void* g_0000000141F67B68;   // 0x0000000141F67B68
extern void* g_0000000141F67B78;   // 0x0000000141F67B78

// 0x0000000141293E80
void** sub_0000000141293E80(void* p1, void** pOut)
{
    sub_000000014128EA00(p1, pOut);
    pOut[0] = g_0000000141F67B68;
    pOut[1] = g_0000000141F67B78;
    return pOut;
}
