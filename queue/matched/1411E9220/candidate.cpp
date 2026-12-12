// Written by port/gen3.py from the disassembly.

void sub_00000001411DE450(void* p1, void* p2);   // 0x00000001411DE450
extern void* g_0000000141F66DE0;   // 0x0000000141F66DE0
extern void* g_0000000141F66C88;   // 0x0000000141F66C88

// 0x00000001411E9220
void** sub_00000001411E9220(void* p1, void** pOut)
{
    sub_00000001411DE450(p1, pOut);
    pOut[0] = g_0000000141F66DE0;
    pOut[1] = g_0000000141F66C88;
    return pOut;
}
