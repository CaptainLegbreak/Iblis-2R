// Written by port/gen3.py from the disassembly.

void sub_00000001411F94C0(void* p1, void* p2);   // 0x00000001411F94C0
extern void* g_0000000141F66E28;   // 0x0000000141F66E28
extern void* g_0000000141F66EA8;   // 0x0000000141F66EA8

// 0x00000001411FD670
void** sub_00000001411FD670(void* p1, void** pOut)
{
    sub_00000001411F94C0(p1, pOut);
    pOut[0] = g_0000000141F66E28;
    pOut[1] = g_0000000141F66EA8;
    return pOut;
}
