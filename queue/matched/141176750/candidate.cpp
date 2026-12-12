// Written by port/gen3.py from the disassembly.

void sub_0000000141173000(void* p1, void* p2);   // 0x0000000141173000
extern void* g_0000000141F66310;   // 0x0000000141F66310
extern void* g_0000000141F66488;   // 0x0000000141F66488

// 0x0000000141176750
void** sub_0000000141176750(void* p1, void** pOut)
{
    sub_0000000141173000(p1, pOut);
    pOut[0] = g_0000000141F66310;
    pOut[1] = g_0000000141F66488;
    return pOut;
}
