// Written by port/gen3.py from the disassembly.

void sub_00000001411AF390(void* p1, void* p2);   // 0x00000001411AF390
extern void* g_0000000141F66748;   // 0x0000000141F66748
extern void* g_0000000141F66778;   // 0x0000000141F66778

// 0x00000001411B2440
void** sub_00000001411B2440(void* p1, void** pOut)
{
    sub_00000001411AF390(p1, pOut);
    pOut[0] = g_0000000141F66748;
    pOut[1] = g_0000000141F66778;
    return pOut;
}
