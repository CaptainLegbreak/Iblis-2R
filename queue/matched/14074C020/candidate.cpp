// Written by port/gen3.py from the disassembly.

void sub_0000000140749DE0(void* p1, void* p2);   // 0x0000000140749DE0
extern void* g_0000000141EF8510;   // 0x0000000141EF8510
extern void* g_0000000141EF8508;   // 0x0000000141EF8508

// 0x000000014074C020
void** sub_000000014074C020(void* p1, void** pOut)
{
    sub_0000000140749DE0(p1, pOut);
    pOut[0] = g_0000000141EF8510;
    pOut[1] = g_0000000141EF8508;
    return pOut;
}
