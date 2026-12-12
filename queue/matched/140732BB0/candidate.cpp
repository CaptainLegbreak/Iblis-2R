// Written by port/gen3.py from the disassembly.

void sub_0000000140731B60(void* p1, void* p2);   // 0x0000000140731B60
extern void* g_0000000141EF8368;   // 0x0000000141EF8368
extern void* g_0000000141EF8378;   // 0x0000000141EF8378

// 0x0000000140732BB0
void** sub_0000000140732BB0(void* p1, void** pOut)
{
    sub_0000000140731B60(p1, pOut);
    pOut[0] = g_0000000141EF8368;
    pOut[1] = g_0000000141EF8378;
    return pOut;
}
