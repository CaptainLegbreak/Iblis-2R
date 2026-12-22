// Written by port/gen3.py from the disassembly.

void sub_00000001411D90F0(void* p1, void* p2);   // 0x00000001411D90F0
extern void* g_0000000141F66B60;   // 0x0000000141F66B60
extern void* g_0000000141F66B50;   // 0x0000000141F66B50

// 0x00000001411DB010
void** sub_00000001411DB010(void* p1, void** pOut)
{
    sub_00000001411D90F0(p1, pOut);
    pOut[0] = g_0000000141F66B60;
    pOut[1] = g_0000000141F66B50;
    return pOut;
}
