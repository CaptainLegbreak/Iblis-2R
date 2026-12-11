// Written by port/gen3.py from the disassembly.

void sub_00000001412A8480(void* p1, void* p2);   // 0x00000001412A8480
extern void* g_0000000141F67D20;   // 0x0000000141F67D20
extern void* g_0000000141F67D50;   // 0x0000000141F67D50

// 0x00000001412AB7B0
void** sub_00000001412AB7B0(void* p1, void** pOut)
{
    sub_00000001412A8480(p1, pOut);
    pOut[0] = g_0000000141F67D20;
    pOut[1] = g_0000000141F67D50;
    return pOut;
}
