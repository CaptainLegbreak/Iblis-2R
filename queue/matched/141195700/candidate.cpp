// Written by port/gen3.py from the disassembly.

void sub_00000001411926F0(void* p1, void* p2);   // 0x00000001411926F0
extern void* g_0000000141F664D0;   // 0x0000000141F664D0
extern void* g_0000000141F66508;   // 0x0000000141F66508

// 0x0000000141195700
void** sub_0000000141195700(void* p1, void** pOut)
{
    sub_00000001411926F0(p1, pOut);
    pOut[0] = g_0000000141F664D0;
    pOut[1] = g_0000000141F66508;
    return pOut;
}
