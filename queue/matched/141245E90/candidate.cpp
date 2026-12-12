// Written by port/gen3.py from the disassembly.

void sub_0000000141244FB0(void* p1, void* p2);   // 0x0000000141244FB0
extern void* g_0000000141F674D8;   // 0x0000000141F674D8
extern void* g_0000000141F674F8;   // 0x0000000141F674F8

// 0x0000000141245E90
void** sub_0000000141245E90(void* p1, void** pOut)
{
    sub_0000000141244FB0(p1, pOut);
    pOut[0] = g_0000000141F674D8;
    pOut[1] = g_0000000141F674F8;
    return pOut;
}
