// Written by port/gen3.py from the disassembly.

void sub_0000000140757140(void* p1, void* p2);   // 0x0000000140757140
extern void* g_0000000141EF85F8;   // 0x0000000141EF85F8
extern void* g_0000000141EF8600;   // 0x0000000141EF8600

// 0x0000000140757D80
void** sub_0000000140757D80(void* p1, void** pOut)
{
    sub_0000000140757140(p1, pOut);
    pOut[0] = g_0000000141EF85F8;
    pOut[1] = g_0000000141EF8600;
    return pOut;
}
