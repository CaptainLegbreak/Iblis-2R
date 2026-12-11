// Written by port/gen3.py from the disassembly.

void sub_0000000141208B20(void* p1, void* p2);   // 0x0000000141208B20
extern void* g_0000000141F66F88;   // 0x0000000141F66F88
extern void* g_0000000141F66F80;   // 0x0000000141F66F80

// 0x00000001412097B0
void** sub_00000001412097B0(void* p1, void** pOut)
{
    sub_0000000141208B20(p1, pOut);
    pOut[0] = g_0000000141F66F88;
    pOut[1] = g_0000000141F66F80;
    return pOut;
}
