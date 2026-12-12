// Written by port/gen3.py from the disassembly.

void sub_00000001412BF1F0(void* p1, void* p2);   // 0x00000001412BF1F0
extern void* g_0000000141F67EC8;   // 0x0000000141F67EC8
extern void* g_0000000141F67EC0;   // 0x0000000141F67EC0

// 0x00000001412C0CD0
void** sub_00000001412C0CD0(void* p1, void** pOut)
{
    sub_00000001412BF1F0(p1, pOut);
    pOut[0] = g_0000000141F67EC8;
    pOut[1] = g_0000000141F67EC0;
    return pOut;
}
