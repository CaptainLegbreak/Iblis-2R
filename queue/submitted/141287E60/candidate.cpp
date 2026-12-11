// Written by port/gen3.py from the disassembly.

void sub_00000001412861F0(void* p1, void* p2);   // 0x00000001412861F0
extern void* g_0000000141F67A68;   // 0x0000000141F67A68
extern void* g_0000000141F67A30;   // 0x0000000141F67A30

// 0x0000000141287E60
void** sub_0000000141287E60(void* p1, void** pOut)
{
    sub_00000001412861F0(p1, pOut);
    pOut[0] = g_0000000141F67A68;
    pOut[1] = g_0000000141F67A30;
    return pOut;
}
