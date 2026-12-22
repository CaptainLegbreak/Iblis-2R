// Written by port/gen3.py from the disassembly.

void sub_00000001411B5FD0(void* p1, void* p2);   // 0x00000001411B5FD0
extern void* g_0000000141F668F0;   // 0x0000000141F668F0
extern void* g_0000000141F667D0;   // 0x0000000141F667D0

// 0x00000001411C0610
void** sub_00000001411C0610(void* p1, void** pOut)
{
    sub_00000001411B5FD0(p1, pOut);
    pOut[0] = g_0000000141F668F0;
    pOut[1] = g_0000000141F667D0;
    return pOut;
}
