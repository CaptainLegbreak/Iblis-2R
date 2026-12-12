// Written by port/gen3.py from the disassembly.

void sub_0000000141173000(void* p1, void* p2);   // 0x0000000141173000
extern void* g_0000000141F664A0;   // 0x0000000141F664A0
extern void* g_0000000141F66268;   // 0x0000000141F66268

// 0x00000001411800E0
void** sub_00000001411800E0(void* p1, void** pOut)
{
    sub_0000000141173000(p1, pOut);
    pOut[0] = g_0000000141F664A0;
    pOut[1] = g_0000000141F66268;
    return pOut;
}
