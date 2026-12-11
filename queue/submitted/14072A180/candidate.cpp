// Written by port/gen3.py from the disassembly.

void sub_0000000140729870(void* p1, void* p2);   // 0x0000000140729870
extern void* g_0000000141EF82D8;   // 0x0000000141EF82D8
extern void* g_0000000141EF82E8;   // 0x0000000141EF82E8

// 0x000000014072A180
void** sub_000000014072A180(void* p1, void** pOut)
{
    sub_0000000140729870(p1, pOut);
    pOut[0] = g_0000000141EF82D8;
    pOut[1] = g_0000000141EF82E8;
    return pOut;
}
