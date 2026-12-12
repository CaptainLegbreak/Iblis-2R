// Written by port/gen3.py from the disassembly.

void sub_000000014121CF70(void* p1, void* p2);   // 0x000000014121CF70
extern void* g_0000000141F671C0;   // 0x0000000141F671C0
extern void* g_0000000141F671C8;   // 0x0000000141F671C8

// 0x0000000141222A10
void** sub_0000000141222A10(void* p1, void** pOut)
{
    sub_000000014121CF70(p1, pOut);
    pOut[0] = g_0000000141F671C0;
    pOut[1] = g_0000000141F671C8;
    return pOut;
}
