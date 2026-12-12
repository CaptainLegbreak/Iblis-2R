// Written by port/gen3.py from the disassembly.

void sub_00000001411D0510(void* p1, void* p2);   // 0x00000001411D0510
extern void* g_0000000141F66A98;   // 0x0000000141F66A98
extern void* g_0000000141F66B10;   // 0x0000000141F66B10

// 0x00000001411D6370
void** sub_00000001411D6370(void* p1, void** pOut)
{
    sub_00000001411D0510(p1, pOut);
    pOut[0] = g_0000000141F66A98;
    pOut[1] = g_0000000141F66B10;
    return pOut;
}
