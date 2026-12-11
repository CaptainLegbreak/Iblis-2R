// Written by port/gen3.py from the disassembly.

void sub_00000001412861F0(void* p1, void* p2);   // 0x00000001412861F0
extern void* g_0000000141F67A60;   // 0x0000000141F67A60
extern void* g_0000000141F67A70;   // 0x0000000141F67A70

// 0x0000000141287630
void** sub_0000000141287630(void* p1, void** pOut)
{
    sub_00000001412861F0(p1, pOut);
    pOut[0] = g_0000000141F67A60;
    pOut[1] = g_0000000141F67A70;
    return pOut;
}
