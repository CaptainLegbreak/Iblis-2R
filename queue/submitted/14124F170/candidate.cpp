// Written by port/gen3.py from the disassembly.

void sub_000000014124C670(void* p1, void* p2);   // 0x000000014124C670
extern void* g_0000000141F67560;   // 0x0000000141F67560
extern void* g_0000000141F67558;   // 0x0000000141F67558

// 0x000000014124F170
void** sub_000000014124F170(void* p1, void** pOut)
{
    sub_000000014124C670(p1, pOut);
    pOut[0] = g_0000000141F67560;
    pOut[1] = g_0000000141F67558;
    return pOut;
}
