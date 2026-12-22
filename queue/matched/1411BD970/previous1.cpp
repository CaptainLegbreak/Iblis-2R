// Written by port/gen3.py from the disassembly.

void sub_00000001411B5FD0(void* p1, void* p2);   // 0x00000001411B5FD0
extern void* g_0000000141F66890;   // 0x0000000141F66890
extern void* g_0000000141F667F8;   // 0x0000000141F667F8

// 0x00000001411BD970
void** sub_00000001411BD970(void* p1, void** pOut)
{
    sub_00000001411B5FD0(p1, pOut);
    pOut[0] = g_0000000141F66890;
    pOut[1] = g_0000000141F667F8;
    return pOut;
}
