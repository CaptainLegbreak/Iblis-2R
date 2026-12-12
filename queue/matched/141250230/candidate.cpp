// Written by port/gen3.py from the disassembly.

void sub_000000014124F760(void* p1, void* p2);   // 0x000000014124F760
extern void* g_0000000141F67568;   // 0x0000000141F67568
extern void* g_0000000141F67578;   // 0x0000000141F67578

// 0x0000000141250230
void** sub_0000000141250230(void* p1, void** pOut)
{
    sub_000000014124F760(p1, pOut);
    pOut[0] = g_0000000141F67568;
    pOut[1] = g_0000000141F67578;
    return pOut;
}
