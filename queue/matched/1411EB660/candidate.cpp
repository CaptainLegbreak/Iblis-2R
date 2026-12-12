// Written by port/gen3.py from the disassembly.

void sub_00000001411DE450(void* p1, void* p2);   // 0x00000001411DE450
extern void* g_0000000141F66D58;   // 0x0000000141F66D58
extern void* g_0000000141F66D28;   // 0x0000000141F66D28

// 0x00000001411EB660
void** sub_00000001411EB660(void* p1, void** pOut)
{
    sub_00000001411DE450(p1, pOut);
    pOut[0] = g_0000000141F66D58;
    pOut[1] = g_0000000141F66D28;
    return pOut;
}
