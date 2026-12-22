// Written by port/gen3.py from the disassembly.

void sub_00000001411D90F0(void* p1, void* p2);   // 0x00000001411D90F0
extern void* g_0000000141F66B98;   // 0x0000000141F66B98
extern void* g_0000000141F66BA0;   // 0x0000000141F66BA0

// 0x00000001411DA410
void** sub_00000001411DA410(void* p1, void** pOut)
{
    sub_00000001411D90F0(p1, pOut);
    pOut[0] = g_0000000141F66B98;
    pOut[1] = g_0000000141F66BA0;
    return pOut;
}
