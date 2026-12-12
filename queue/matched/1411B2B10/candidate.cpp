// Written by port/gen3.py from the disassembly.

void sub_00000001411AF390(void* p1, void* p2);   // 0x00000001411AF390
extern void* g_0000000141F66790;   // 0x0000000141F66790
extern void* g_0000000141F66798;   // 0x0000000141F66798

// 0x00000001411B2B10
void** sub_00000001411B2B10(void* p1, void** pOut)
{
    sub_00000001411AF390(p1, pOut);
    pOut[0] = g_0000000141F66790;
    pOut[1] = g_0000000141F66798;
    return pOut;
}
