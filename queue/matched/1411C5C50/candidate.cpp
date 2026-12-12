// Written by port/gen3.py from the disassembly.

void sub_00000001411C5170(void* p1, void* p2);   // 0x00000001411C5170
extern void* g_0000000141F66960;   // 0x0000000141F66960
extern void* g_0000000141F66958;   // 0x0000000141F66958

// 0x00000001411C5C50
void** sub_00000001411C5C50(void* p1, void** pOut)
{
    sub_00000001411C5170(p1, pOut);
    pOut[0] = g_0000000141F66960;
    pOut[1] = g_0000000141F66958;
    return pOut;
}
