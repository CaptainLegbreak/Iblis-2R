// Written by port/gen3.py from the disassembly.

void sub_0000000140744E90(void* p1, void* p2);   // 0x0000000140744E90
extern void* g_0000000141EF84C8;   // 0x0000000141EF84C8
extern void* g_0000000141EF84B0;   // 0x0000000141EF84B0

// 0x0000000140746070
void** sub_0000000140746070(void* p1, void** pOut)
{
    sub_0000000140744E90(p1, pOut);
    pOut[0] = g_0000000141EF84C8;
    pOut[1] = g_0000000141EF84B0;
    return pOut;
}
