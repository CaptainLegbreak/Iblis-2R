// Written by port/gen3.py from the disassembly.

void sub_00000001411DE450(void* p1, void* p2);   // 0x00000001411DE450
extern void* g_0000000141F66C18;   // 0x0000000141F66C18
extern void* g_0000000141F66CF8;   // 0x0000000141F66CF8

// 0x00000001411F52A0
void** sub_00000001411F52A0(void* p1, void** pOut)
{
    sub_00000001411DE450(p1, pOut);
    pOut[0] = g_0000000141F66C18;
    pOut[1] = g_0000000141F66CF8;
    return pOut;
}
