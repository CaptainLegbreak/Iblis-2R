// Written by port/gen3.py from the disassembly.

void sub_000000014127A900(void* p1, void* p2);   // 0x000000014127A900
extern void* g_0000000141F67930;   // 0x0000000141F67930
extern void* g_0000000141F67940;   // 0x0000000141F67940

// 0x000000014127B440
void** sub_000000014127B440(void* p1, void** pOut)
{
    sub_000000014127A900(p1, pOut);
    pOut[0] = g_0000000141F67930;
    pOut[1] = g_0000000141F67940;
    return pOut;
}
