// Written by port/gen3.py from the disassembly.

void sub_00000001412C1A20(void* p1, void* p2);   // 0x00000001412C1A20
extern void* g_0000000141F67EF8;   // 0x0000000141F67EF8
extern void* g_0000000141F67ED8;   // 0x0000000141F67ED8

// 0x00000001412C2620
void** sub_00000001412C2620(void* p1, void** pOut)
{
    sub_00000001412C1A20(p1, pOut);
    pOut[0] = g_0000000141F67EF8;
    pOut[1] = g_0000000141F67ED8;
    return pOut;
}
