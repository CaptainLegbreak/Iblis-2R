// Written by port/gen3.py from the disassembly.

void sub_00000001411B5FD0(void* p1, void* p2);   // 0x00000001411B5FD0
extern void* g_0000000141F668E0;   // 0x0000000141F668E0
extern void* g_0000000141F66878;   // 0x0000000141F66878

// 0x00000001411B9110
void** sub_00000001411B9110(void* p1, void** pOut)
{
    sub_00000001411B5FD0(p1, pOut);
    pOut[0] = g_0000000141F668E0;
    pOut[1] = g_0000000141F66878;
    return pOut;
}
