// Written by port/gen3.py from the disassembly.

void sub_00000001411D90F0(void* p1, void* p2);   // 0x00000001411D90F0
extern void* g_0000000141F66B58;   // 0x0000000141F66B58
extern void* g_0000000141F66B68;   // 0x0000000141F66B68

// 0x00000001411DADC0
void** sub_00000001411DADC0(void* p1, void** pOut)
{
    sub_00000001411D90F0(p1, pOut);
    pOut[0] = g_0000000141F66B58;
    pOut[1] = g_0000000141F66B68;
    return pOut;
}
