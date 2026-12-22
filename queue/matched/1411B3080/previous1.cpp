// Written by port/gen3.py from the disassembly.

void sub_00000001411AF390(void* p1, void* p2);   // 0x00000001411AF390
extern void* g_0000000141F666F0;   // 0x0000000141F666F0
extern void* g_0000000141F66700;   // 0x0000000141F66700

// 0x00000001411B3080
void** sub_00000001411B3080(void* p1, void** pOut)
{
    sub_00000001411AF390(p1, pOut);
    pOut[0] = g_0000000141F666F0;
    pOut[1] = g_0000000141F66700;
    return pOut;
}
