// Written by port/gen3.py from the disassembly.

void sub_00000001411926F0(void* p1, void* p2);   // 0x00000001411926F0
extern void* g_0000000141F664C8;   // 0x0000000141F664C8
extern void* g_0000000141F66520;   // 0x0000000141F66520

// 0x0000000141194F80
void** sub_0000000141194F80(void* p1, void** pOut)
{
    sub_00000001411926F0(p1, pOut);
    pOut[0] = g_0000000141F664C8;
    pOut[1] = g_0000000141F66520;
    return pOut;
}
