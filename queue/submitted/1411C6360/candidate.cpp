// Written by port/gen3.py from the disassembly.

void sub_00000001411C5170(void* p1, void* p2);   // 0x00000001411C5170
extern void* g_0000000141F66970;   // 0x0000000141F66970
extern void* g_0000000141F66978;   // 0x0000000141F66978

// 0x00000001411C6360
void** sub_00000001411C6360(void* p1, void** pOut)
{
    sub_00000001411C5170(p1, pOut);
    pOut[0] = g_0000000141F66970;
    pOut[1] = g_0000000141F66978;
    return pOut;
}
