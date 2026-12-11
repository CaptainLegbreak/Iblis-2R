// Written by port/gen3.py from the disassembly.

void sub_00000001412A0140(void* p1, void* p2);   // 0x00000001412A0140
extern void* g_0000000141F67CA0;   // 0x0000000141F67CA0
extern void* g_0000000141F67CA8;   // 0x0000000141F67CA8

// 0x00000001412A3ED0
void** sub_00000001412A3ED0(void* p1, void** pOut)
{
    sub_00000001412A0140(p1, pOut);
    pOut[0] = g_0000000141F67CA0;
    pOut[1] = g_0000000141F67CA8;
    return pOut;
}
