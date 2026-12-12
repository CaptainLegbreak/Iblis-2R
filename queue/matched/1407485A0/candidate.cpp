// Written by port/gen3.py from the disassembly.

void sub_0000000140747450(void* p1, void* p2);   // 0x0000000140747450
extern void* g_0000000141EF84E0;   // 0x0000000141EF84E0
extern void* g_0000000141EF84D0;   // 0x0000000141EF84D0

// 0x00000001407485A0
void** sub_00000001407485A0(void* p1, void** pOut)
{
    sub_0000000140747450(p1, pOut);
    pOut[0] = g_0000000141EF84E0;
    pOut[1] = g_0000000141EF84D0;
    return pOut;
}
