// Written by port/gen3.py from the disassembly.

void sub_0000000141173000(void* p1, void* p2);   // 0x0000000141173000
extern void* g_0000000141F664B0;   // 0x0000000141F664B0
extern void* g_0000000141F66298;   // 0x0000000141F66298

// 0x0000000141189C80
void** sub_0000000141189C80(void* p1, void** pOut)
{
    sub_0000000141173000(p1, pOut);
    pOut[0] = g_0000000141F664B0;
    pOut[1] = g_0000000141F66298;
    return pOut;
}
