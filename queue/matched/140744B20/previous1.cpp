// Written by port/gen3.py from the disassembly.

void sub_00000001407439E0(void* p1, void* p2);   // 0x00000001407439E0
extern void* g_0000000141EF8498;   // 0x0000000141EF8498
extern void* g_0000000141EF84A0;   // 0x0000000141EF84A0

// 0x0000000140744B20
void** sub_0000000140744B20(void* p1, void** pOut)
{
    sub_00000001407439E0(p1, pOut);
    pOut[0] = g_0000000141EF8498;
    pOut[1] = g_0000000141EF84A0;
    return pOut;
}
