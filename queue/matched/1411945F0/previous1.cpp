// Written by port/gen3.py from the disassembly.

void sub_00000001411926F0(void* p1, void* p2);   // 0x00000001411926F0
extern void* g_0000000141F664D8;   // 0x0000000141F664D8
extern void* g_0000000141F66518;   // 0x0000000141F66518

// 0x00000001411945F0
void** sub_00000001411945F0(void* p1, void** pOut)
{
    sub_00000001411926F0(p1, pOut);
    pOut[0] = g_0000000141F664D8;
    pOut[1] = g_0000000141F66518;
    return pOut;
}
