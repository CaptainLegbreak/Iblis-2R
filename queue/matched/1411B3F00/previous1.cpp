// Written by port/gen3.py from the disassembly.

void sub_00000001411AF390(void* p1, void* p2);   // 0x00000001411AF390
extern void* g_0000000141F66760;   // 0x0000000141F66760
extern void* g_0000000141F666E0;   // 0x0000000141F666E0

// 0x00000001411B3F00
void** sub_00000001411B3F00(void* p1, void** pOut)
{
    sub_00000001411AF390(p1, pOut);
    pOut[0] = g_0000000141F66760;
    pOut[1] = g_0000000141F666E0;
    return pOut;
}
