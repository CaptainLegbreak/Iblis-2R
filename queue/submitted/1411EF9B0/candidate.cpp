// Written by port/gen3.py from the disassembly.

void sub_00000001411DE450(void* p1, void* p2);   // 0x00000001411DE450
extern void* g_0000000141F66E10;   // 0x0000000141F66E10
extern void* g_0000000141F66D50;   // 0x0000000141F66D50

// 0x00000001411EF9B0
void** sub_00000001411EF9B0(void* p1, void** pOut)
{
    sub_00000001411DE450(p1, pOut);
    pOut[0] = g_0000000141F66E10;
    pOut[1] = g_0000000141F66D50;
    return pOut;
}
