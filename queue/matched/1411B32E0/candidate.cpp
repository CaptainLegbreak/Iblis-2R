// Written by port/gen3.py from the disassembly.

void sub_00000001411AF390(void* p1, void* p2);   // 0x00000001411AF390
extern void* g_0000000141F666F8;   // 0x0000000141F666F8
extern void* g_0000000141F66730;   // 0x0000000141F66730

// 0x00000001411B32E0
void** sub_00000001411B32E0(void* p1, void** pOut)
{
    sub_00000001411AF390(p1, pOut);
    pOut[0] = g_0000000141F666F8;
    pOut[1] = g_0000000141F66730;
    return pOut;
}
