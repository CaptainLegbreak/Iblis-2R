// Written by port/gen3.py from the disassembly.

void sub_00000001411FEC50(void* p1, void* p2);   // 0x00000001411FEC50
extern void* g_0000000141F66EF0;   // 0x0000000141F66EF0
extern void* g_0000000141F66EE8;   // 0x0000000141F66EE8

// 0x0000000141202310
void** sub_0000000141202310(void* p1, void** pOut)
{
    sub_00000001411FEC50(p1, pOut);
    pOut[0] = g_0000000141F66EF0;
    pOut[1] = g_0000000141F66EE8;
    return pOut;
}
