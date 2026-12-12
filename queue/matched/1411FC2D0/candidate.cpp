// Written by port/gen3.py from the disassembly.

void sub_00000001411F94C0(void* p1, void* p2);   // 0x00000001411F94C0
extern void* g_0000000141F66E18;   // 0x0000000141F66E18
extern void* g_0000000141F66E90;   // 0x0000000141F66E90

// 0x00000001411FC2D0
void** sub_00000001411FC2D0(void* p1, void** pOut)
{
    sub_00000001411F94C0(p1, pOut);
    pOut[0] = g_0000000141F66E18;
    pOut[1] = g_0000000141F66E90;
    return pOut;
}
