// Written by port/gen3.py from the disassembly.

void sub_0000000140714010(void* p1, void* p2);   // 0x0000000140714010
extern void* g_0000000141EF81B8;   // 0x0000000141EF81B8
extern void* g_0000000141EF81A0;   // 0x0000000141EF81A0

// 0x0000000140716DD0
void** sub_0000000140716DD0(void* p1, void** pOut)
{
    sub_0000000140714010(p1, pOut);
    pOut[0] = g_0000000141EF81B8;
    pOut[1] = g_0000000141EF81A0;
    return pOut;
}
