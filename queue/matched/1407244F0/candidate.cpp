// Written by port/gen3.py from the disassembly.

void sub_0000000140722210(void* p1, void* p2);   // 0x0000000140722210
extern void* g_0000000141EF8278;   // 0x0000000141EF8278
extern void* g_0000000141EF8280;   // 0x0000000141EF8280

// 0x00000001407244F0
void** sub_00000001407244F0(void* p1, void** pOut)
{
    sub_0000000140722210(p1, pOut);
    pOut[0] = g_0000000141EF8278;
    pOut[1] = g_0000000141EF8280;
    return pOut;
}
