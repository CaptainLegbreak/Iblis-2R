// Written by port/gen3.py from the disassembly.

void sub_00000001411B5FD0(void* p1, void* p2);   // 0x00000001411B5FD0
extern void* g_0000000141F66850;   // 0x0000000141F66850
extern void* g_0000000141F668A8;   // 0x0000000141F668A8

// 0x00000001411B8E10
void** sub_00000001411B8E10(void* p1, void** pOut)
{
    sub_00000001411B5FD0(p1, pOut);
    pOut[0] = g_0000000141F66850;
    pOut[1] = g_0000000141F668A8;
    return pOut;
}
