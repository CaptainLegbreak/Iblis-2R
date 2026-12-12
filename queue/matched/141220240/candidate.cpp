// Written by port/gen3.py from the disassembly.

void sub_000000014121CF70(void* p1, void* p2);   // 0x000000014121CF70
extern void* g_0000000141F671A0;   // 0x0000000141F671A0
extern void* g_0000000141F671B0;   // 0x0000000141F671B0

// 0x0000000141220240
void** sub_0000000141220240(void* p1, void** pOut)
{
    sub_000000014121CF70(p1, pOut);
    pOut[0] = g_0000000141F671A0;
    pOut[1] = g_0000000141F671B0;
    return pOut;
}
