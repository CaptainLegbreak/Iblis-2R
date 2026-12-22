// Written by port/gen3.py from the disassembly.

void sub_0000000141269F20(void* p1, void* p2);   // 0x0000000141269F20
extern void* g_0000000141F677D0;   // 0x0000000141F677D0
extern void* g_0000000141F67848;   // 0x0000000141F67848

// 0x00000001412700A0
void** sub_00000001412700A0(void* p1, void** pOut)
{
    sub_0000000141269F20(p1, pOut);
    pOut[0] = g_0000000141F677D0;
    pOut[1] = g_0000000141F67848;
    return pOut;
}
