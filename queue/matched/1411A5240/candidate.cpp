// Written by port/gen3.py from the disassembly.

void sub_000000014119B460(void* p1, void* p2);   // 0x000000014119B460
extern void* g_0000000141F66570;   // 0x0000000141F66570
extern void* g_0000000141F66630;   // 0x0000000141F66630

// 0x00000001411A5240
void** sub_00000001411A5240(void* p1, void** pOut)
{
    sub_000000014119B460(p1, pOut);
    pOut[0] = g_0000000141F66570;
    pOut[1] = g_0000000141F66630;
    return pOut;
}
