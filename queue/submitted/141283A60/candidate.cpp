// Written by port/gen3.py from the disassembly.

void sub_0000000141282DE0(void* p1, void* p2);   // 0x0000000141282DE0
extern void* g_0000000141F67A28;   // 0x0000000141F67A28
extern void* g_0000000141F67A20;   // 0x0000000141F67A20

// 0x0000000141283A60
void** sub_0000000141283A60(void* p1, void** pOut)
{
    sub_0000000141282DE0(p1, pOut);
    pOut[0] = g_0000000141F67A28;
    pOut[1] = g_0000000141F67A20;
    return pOut;
}
