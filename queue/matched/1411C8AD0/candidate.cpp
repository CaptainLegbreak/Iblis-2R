// Written by port/gen3.py from the disassembly.

void sub_00000001411C6820(void* p1, void* p2);   // 0x00000001411C6820
extern void* g_0000000141F66980;   // 0x0000000141F66980
extern void* g_0000000141F66988;   // 0x0000000141F66988

// 0x00000001411C8AD0
void** sub_00000001411C8AD0(void* p1, void** pOut)
{
    sub_00000001411C6820(p1, pOut);
    pOut[0] = g_0000000141F66980;
    pOut[1] = g_0000000141F66988;
    return pOut;
}
