// Written by port/gen3.py from the disassembly.

void sub_00000001411F94C0(void* p1, void* p2);   // 0x00000001411F94C0
extern void* g_0000000141F66E98;   // 0x0000000141F66E98
extern void* g_0000000141F66E40;   // 0x0000000141F66E40

// 0x00000001411FB980
void** sub_00000001411FB980(void* p1, void** pOut)
{
    sub_00000001411F94C0(p1, pOut);
    pOut[0] = g_0000000141F66E98;
    pOut[1] = g_0000000141F66E40;
    return pOut;
}
