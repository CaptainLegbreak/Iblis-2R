// Written by port/gen3.py from the disassembly.

void sub_0000000141173000(void* p1, void* p2);   // 0x0000000141173000
extern void* g_0000000141F66440;   // 0x0000000141F66440
extern void* g_0000000141F662A8;   // 0x0000000141F662A8

// 0x0000000141179700
void** sub_0000000141179700(void* p1, void** pOut)
{
    sub_0000000141173000(p1, pOut);
    pOut[0] = g_0000000141F66440;
    pOut[1] = g_0000000141F662A8;
    return pOut;
}
