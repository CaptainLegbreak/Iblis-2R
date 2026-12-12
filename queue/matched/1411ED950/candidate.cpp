// Written by port/gen3.py from the disassembly.

void sub_00000001411DE450(void* p1, void* p2);   // 0x00000001411DE450
extern void* g_0000000141F66D00;   // 0x0000000141F66D00
extern void* g_0000000141F66C68;   // 0x0000000141F66C68

// 0x00000001411ED950
void** sub_00000001411ED950(void* p1, void** pOut)
{
    sub_00000001411DE450(p1, pOut);
    pOut[0] = g_0000000141F66D00;
    pOut[1] = g_0000000141F66C68;
    return pOut;
}
