// Written by port/gen3.py from the disassembly.

void sub_00000001411FEC50(void* p1, void* p2);   // 0x00000001411FEC50
extern void* g_0000000141F66F08;   // 0x0000000141F66F08
extern void* g_0000000141F66F10;   // 0x0000000141F66F10

// 0x0000000141200660
void** sub_0000000141200660(void* p1, void** pOut)
{
    sub_00000001411FEC50(p1, pOut);
    pOut[0] = g_0000000141F66F08;
    pOut[1] = g_0000000141F66F10;
    return pOut;
}
