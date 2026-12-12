// Written by port/gen3.py from the disassembly.

void sub_00000001412C2D30(void* p1, void* p2);   // 0x00000001412C2D30
extern void* g_0000000141F67F30;   // 0x0000000141F67F30
extern void* g_0000000141F67F28;   // 0x0000000141F67F28

// 0x00000001412C3870
void** sub_00000001412C3870(void* p1, void** pOut)
{
    sub_00000001412C2D30(p1, pOut);
    pOut[0] = g_0000000141F67F30;
    pOut[1] = g_0000000141F67F28;
    return pOut;
}
