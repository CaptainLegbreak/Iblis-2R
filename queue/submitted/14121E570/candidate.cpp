// Written by port/gen3.py from the disassembly.

void sub_000000014121CF70(void* p1, void* p2);   // 0x000000014121CF70
extern void* g_0000000141F671E8;   // 0x0000000141F671E8
extern void* g_0000000141F671F0;   // 0x0000000141F671F0

// 0x000000014121E570
void** sub_000000014121E570(void* p1, void** pOut)
{
    sub_000000014121CF70(p1, pOut);
    pOut[0] = g_0000000141F671E8;
    pOut[1] = g_0000000141F671F0;
    return pOut;
}
