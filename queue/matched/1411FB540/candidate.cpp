// Written by port/gen3.py from the disassembly.

void sub_00000001411F94C0(void* p1, void* p2);   // 0x00000001411F94C0
extern void* g_0000000141F66E58;   // 0x0000000141F66E58
extern void* g_0000000141F66E60;   // 0x0000000141F66E60

// 0x00000001411FB540
void** sub_00000001411FB540(void* p1, void** pOut)
{
    sub_00000001411F94C0(p1, pOut);
    pOut[0] = g_0000000141F66E58;
    pOut[1] = g_0000000141F66E60;
    return pOut;
}
