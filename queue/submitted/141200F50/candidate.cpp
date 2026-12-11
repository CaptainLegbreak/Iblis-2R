// Written by port/gen3.py from the disassembly.

void sub_00000001411FEC50(void* p1, void* p2);   // 0x00000001411FEC50
extern void* g_0000000141F66EB8;   // 0x0000000141F66EB8
extern void* g_0000000141F66ED8;   // 0x0000000141F66ED8

// 0x0000000141200F50
void** sub_0000000141200F50(void* p1, void** pOut)
{
    sub_00000001411FEC50(p1, pOut);
    pOut[0] = g_0000000141F66EB8;
    pOut[1] = g_0000000141F66ED8;
    return pOut;
}
