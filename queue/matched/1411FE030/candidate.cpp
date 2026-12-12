// Written by port/gen3.py from the disassembly.

void sub_00000001411F94C0(void* p1, void* p2);   // 0x00000001411F94C0
extern void* g_0000000141F66E88;   // 0x0000000141F66E88
extern void* g_0000000141F66E78;   // 0x0000000141F66E78

// 0x00000001411FE030
void** sub_00000001411FE030(void* p1, void** pOut)
{
    sub_00000001411F94C0(p1, pOut);
    pOut[0] = g_0000000141F66E88;
    pOut[1] = g_0000000141F66E78;
    return pOut;
}
