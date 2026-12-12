// Written by port/gen3.py from the disassembly.

void sub_00000001411F94C0(void* p1, void* p2);   // 0x00000001411F94C0
extern void* g_0000000141F66E38;   // 0x0000000141F66E38
extern void* g_0000000141F66E30;   // 0x0000000141F66E30

// 0x00000001411FAB50
void** sub_00000001411FAB50(void* p1, void** pOut)
{
    sub_00000001411F94C0(p1, pOut);
    pOut[0] = g_0000000141F66E38;
    pOut[1] = g_0000000141F66E30;
    return pOut;
}
