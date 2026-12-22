// Written by port/gen3.py from the disassembly.

void sub_00000001412C1A20(void* p1, void* p2);   // 0x00000001412C1A20
extern void* g_0000000141F67EE8;   // 0x0000000141F67EE8
extern void* g_0000000141F67EF0;   // 0x0000000141F67EF0

// 0x00000001412C2290
void** sub_00000001412C2290(void* p1, void** pOut)
{
    sub_00000001412C1A20(p1, pOut);
    pOut[0] = g_0000000141F67EE8;
    pOut[1] = g_0000000141F67EF0;
    return pOut;
}
