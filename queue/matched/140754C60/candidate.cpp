// Written by port/gen3.py from the disassembly.

void sub_00000001407542A0(void* p1, void* p2);   // 0x00000001407542A0
extern void* g_0000000141EF85B8;   // 0x0000000141EF85B8
extern void* g_0000000141EF85A8;   // 0x0000000141EF85A8

// 0x0000000140754C60
void** sub_0000000140754C60(void* p1, void** pOut)
{
    sub_00000001407542A0(p1, pOut);
    pOut[0] = g_0000000141EF85B8;
    pOut[1] = g_0000000141EF85A8;
    return pOut;
}
