// Written by port/gen3.py from the disassembly.

void sub_00000001411C9580(void* p1, void* p2);   // 0x00000001411C9580
extern void* g_0000000141F66A28;   // 0x0000000141F66A28
extern void* g_0000000141F669F0;   // 0x0000000141F669F0

// 0x00000001411CDA10
void** sub_00000001411CDA10(void* p1, void** pOut)
{
    sub_00000001411C9580(p1, pOut);
    pOut[0] = g_0000000141F66A28;
    pOut[1] = g_0000000141F669F0;
    return pOut;
}
