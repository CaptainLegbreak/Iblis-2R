// Written by port/gen3.py from the disassembly.

void sub_00000001411D0510(void* p1, void* p2);   // 0x00000001411D0510
extern void* g_0000000141F66A68;   // 0x0000000141F66A68
extern void* g_0000000141F66B40;   // 0x0000000141F66B40

// 0x00000001411D2CD0
void** sub_00000001411D2CD0(void* p1, void** pOut)
{
    sub_00000001411D0510(p1, pOut);
    pOut[0] = g_0000000141F66A68;
    pOut[1] = g_0000000141F66B40;
    return pOut;
}
