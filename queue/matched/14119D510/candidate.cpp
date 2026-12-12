// Written by port/gen3.py from the disassembly.

void sub_000000014119B460(void* p1, void* p2);   // 0x000000014119B460
extern void* g_0000000141F66568;   // 0x0000000141F66568
extern void* g_0000000141F66598;   // 0x0000000141F66598

// 0x000000014119D510
void** sub_000000014119D510(void* p1, void** pOut)
{
    sub_000000014119B460(p1, pOut);
    pOut[0] = g_0000000141F66568;
    pOut[1] = g_0000000141F66598;
    return pOut;
}
