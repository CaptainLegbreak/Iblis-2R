// Written by port/gen3.py from the disassembly.

void sub_0000000140714010(void* p1, void* p2);   // 0x0000000140714010
extern void* g_0000000141EF81B0;   // 0x0000000141EF81B0
extern void* g_0000000141EF81A8;   // 0x0000000141EF81A8

// 0x0000000140715050
void** sub_0000000140715050(void* p1, void** pOut)
{
    sub_0000000140714010(p1, pOut);
    pOut[0] = g_0000000141EF81B0;
    pOut[1] = g_0000000141EF81A8;
    return pOut;
}
