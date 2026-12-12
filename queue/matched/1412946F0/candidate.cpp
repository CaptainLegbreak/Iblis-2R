// Written by port/gen3.py from the disassembly.

void sub_000000014128EA00(void* p1, void* p2);   // 0x000000014128EA00
extern void* g_0000000141F67B60;   // 0x0000000141F67B60
extern void* g_0000000141F67B70;   // 0x0000000141F67B70

// 0x00000001412946F0
void** sub_00000001412946F0(void* p1, void** pOut)
{
    sub_000000014128EA00(p1, pOut);
    pOut[0] = g_0000000141F67B60;
    pOut[1] = g_0000000141F67B70;
    return pOut;
}
