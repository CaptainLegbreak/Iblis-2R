// Written by port/gen3.py from the disassembly.

void sub_00000001411FEC50(void* p1, void* p2);   // 0x00000001411FEC50
extern void* g_0000000141F66EB0;   // 0x0000000141F66EB0
extern void* g_0000000141F66EF8;   // 0x0000000141F66EF8

// 0x0000000141201750
void** sub_0000000141201750(void* p1, void** pOut)
{
    sub_00000001411FEC50(p1, pOut);
    pOut[0] = g_0000000141F66EB0;
    pOut[1] = g_0000000141F66EF8;
    return pOut;
}
