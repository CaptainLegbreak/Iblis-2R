// Written by port/gen3.py from the disassembly.

void sub_00000001411B5FD0(void* p1, void* p2);   // 0x00000001411B5FD0
extern void* g_0000000141F667D8;   // 0x0000000141F667D8
extern void* g_0000000141F66900;   // 0x0000000141F66900

// 0x00000001411BD280
void** sub_00000001411BD280(void* p1, void** pOut)
{
    sub_00000001411B5FD0(p1, pOut);
    pOut[0] = g_0000000141F667D8;
    pOut[1] = g_0000000141F66900;
    return pOut;
}
