// Written by port/gen3.py from the disassembly.

void sub_0000000141173000(void* p1, void* p2);   // 0x0000000141173000
extern void* g_0000000141F66450;   // 0x0000000141F66450
extern void* g_0000000141F662D0;   // 0x0000000141F662D0

// 0x00000001411843A0
void** sub_00000001411843A0(void* p1, void** pOut)
{
    sub_0000000141173000(p1, pOut);
    pOut[0] = g_0000000141F66450;
    pOut[1] = g_0000000141F662D0;
    return pOut;
}
