// Written by port/gen3.py from the disassembly.

void sub_0000000141173000(void* p1, void* p2);   // 0x0000000141173000
extern void* g_0000000141F66260;   // 0x0000000141F66260
extern void* g_0000000141F664A8;   // 0x0000000141F664A8

// 0x00000001411858C0
void** sub_00000001411858C0(void* p1, void** pOut)
{
    sub_0000000141173000(p1, pOut);
    pOut[0] = g_0000000141F66260;
    pOut[1] = g_0000000141F664A8;
    return pOut;
}
