// Written by port/gen3.py from the disassembly.

void sub_0000000141173000(void* p1, void* p2);   // 0x0000000141173000
extern void* g_0000000141F66250;   // 0x0000000141F66250
extern void* g_0000000141F66270;   // 0x0000000141F66270

// 0x0000000141178750
void** sub_0000000141178750(void* p1, void** pOut)
{
    sub_0000000141173000(p1, pOut);
    pOut[0] = g_0000000141F66250;
    pOut[1] = g_0000000141F66270;
    return pOut;
}
