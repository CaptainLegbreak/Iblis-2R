// Written by port/gen3.py from the disassembly.

void sub_00000001412B2E60(void* p1, void* p2);   // 0x00000001412B2E60
extern void* g_0000000141F67DE0;   // 0x0000000141F67DE0
extern void* g_0000000141F67DD8;   // 0x0000000141F67DD8

// 0x00000001412B5750
void** sub_00000001412B5750(void* p1, void** pOut)
{
    sub_00000001412B2E60(p1, pOut);
    pOut[0] = g_0000000141F67DE0;
    pOut[1] = g_0000000141F67DD8;
    return pOut;
}
