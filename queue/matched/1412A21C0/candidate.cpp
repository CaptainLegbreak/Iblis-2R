// Written by port/gen3.py from the disassembly.

void sub_00000001412A0140(void* p1, void* p2);   // 0x00000001412A0140
extern void* g_0000000141F67CB0;   // 0x0000000141F67CB0
extern void* g_0000000141F67C78;   // 0x0000000141F67C78

// 0x00000001412A21C0
void** sub_00000001412A21C0(void* p1, void** pOut)
{
    sub_00000001412A0140(p1, pOut);
    pOut[0] = g_0000000141F67CB0;
    pOut[1] = g_0000000141F67C78;
    return pOut;
}
