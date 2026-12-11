// Written by port/gen3.py from the disassembly.

void sub_0000000140744E90(void* p1, void* p2);   // 0x0000000140744E90
extern void* g_0000000141EF84C0;   // 0x0000000141EF84C0
extern void* g_0000000141EF84A8;   // 0x0000000141EF84A8

// 0x0000000140746DB0
void** sub_0000000140746DB0(void* p1, void** pOut)
{
    sub_0000000140744E90(p1, pOut);
    pOut[0] = g_0000000141EF84C0;
    pOut[1] = g_0000000141EF84A8;
    return pOut;
}
