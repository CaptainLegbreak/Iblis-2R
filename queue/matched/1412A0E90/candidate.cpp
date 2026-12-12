// Written by port/gen3.py from the disassembly.

void sub_00000001412A0140(void* p1, void* p2);   // 0x00000001412A0140
extern void* g_0000000141F67C50;   // 0x0000000141F67C50
extern void* g_0000000141F67CB8;   // 0x0000000141F67CB8

// 0x00000001412A0E90
void** sub_00000001412A0E90(void* p1, void** pOut)
{
    sub_00000001412A0140(p1, pOut);
    pOut[0] = g_0000000141F67C50;
    pOut[1] = g_0000000141F67CB8;
    return pOut;
}
