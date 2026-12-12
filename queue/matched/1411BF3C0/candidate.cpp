// Written by port/gen3.py from the disassembly.

void sub_00000001411B5FD0(void* p1, void* p2);   // 0x00000001411B5FD0
extern void* g_0000000141F66810;   // 0x0000000141F66810
extern void* g_0000000141F668A0;   // 0x0000000141F668A0

// 0x00000001411BF3C0
void** sub_00000001411BF3C0(void* p1, void** pOut)
{
    sub_00000001411B5FD0(p1, pOut);
    pOut[0] = g_0000000141F66810;
    pOut[1] = g_0000000141F668A0;
    return pOut;
}
