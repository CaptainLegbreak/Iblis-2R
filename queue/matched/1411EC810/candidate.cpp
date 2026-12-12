// Written by port/gen3.py from the disassembly.

void sub_00000001411DE450(void* p1, void* p2);   // 0x00000001411DE450
extern void* g_0000000141F66DC0;   // 0x0000000141F66DC0
extern void* g_0000000141F66CB8;   // 0x0000000141F66CB8

// 0x00000001411EC810
void** sub_00000001411EC810(void* p1, void** pOut)
{
    sub_00000001411DE450(p1, pOut);
    pOut[0] = g_0000000141F66DC0;
    pOut[1] = g_0000000141F66CB8;
    return pOut;
}
