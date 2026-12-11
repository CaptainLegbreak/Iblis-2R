// Written by port/gen3.py from the disassembly.

void sub_000000014125EF40(void* p1, void* p2);   // 0x000000014125EF40
extern void* g_0000000141F67700;   // 0x0000000141F67700
extern void* g_0000000141F67710;   // 0x0000000141F67710

// 0x00000001412604B0
void** sub_00000001412604B0(void* p1, void** pOut)
{
    sub_000000014125EF40(p1, pOut);
    pOut[0] = g_0000000141F67700;
    pOut[1] = g_0000000141F67710;
    return pOut;
}
