// Written by port/gen3.py from the disassembly.

void sub_0000000141262CB0(void* p1, void* p2);   // 0x0000000141262CB0
extern void* g_0000000141F67758;   // 0x0000000141F67758
extern void* g_0000000141F67748;   // 0x0000000141F67748

// 0x00000001412666E0
void** sub_00000001412666E0(void* p1, void** pOut)
{
    sub_0000000141262CB0(p1, pOut);
    pOut[0] = g_0000000141F67758;
    pOut[1] = g_0000000141F67748;
    return pOut;
}
