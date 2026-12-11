// Written by port/gen3.py from the disassembly.

void sub_00000001411C9580(void* p1, void* p2);   // 0x00000001411C9580
extern void* g_0000000141F66A48;   // 0x0000000141F66A48
extern void* g_0000000141F669D8;   // 0x0000000141F669D8

// 0x00000001411CF1D0
void** sub_00000001411CF1D0(void* p1, void** pOut)
{
    sub_00000001411C9580(p1, pOut);
    pOut[0] = g_0000000141F66A48;
    pOut[1] = g_0000000141F669D8;
    return pOut;
}
