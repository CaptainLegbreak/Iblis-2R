// Written by port/gen3.py from the disassembly.

void sub_00000001411AF390(void* p1, void* p2);   // 0x00000001411AF390
extern void* g_0000000141F66768;   // 0x0000000141F66768
extern void* g_0000000141F667A0;   // 0x0000000141F667A0

// 0x00000001411B3CA0
void** sub_00000001411B3CA0(void* p1, void** pOut)
{
    sub_00000001411AF390(p1, pOut);
    pOut[0] = g_0000000141F66768;
    pOut[1] = g_0000000141F667A0;
    return pOut;
}
