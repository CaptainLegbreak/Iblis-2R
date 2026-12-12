// Written by port/gen3.py from the disassembly.

void sub_0000000140741540(void* p1, void* p2);   // 0x0000000140741540
extern void* g_0000000141EF8460;   // 0x0000000141EF8460
extern void* g_0000000141EF8470;   // 0x0000000141EF8470

// 0x00000001407425E0
void** sub_00000001407425E0(void* p1, void** pOut)
{
    sub_0000000140741540(p1, pOut);
    pOut[0] = g_0000000141EF8460;
    pOut[1] = g_0000000141EF8470;
    return pOut;
}
