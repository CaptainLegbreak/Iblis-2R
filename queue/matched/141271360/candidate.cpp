// Written by port/gen3.py from the disassembly.

void sub_00000001412707A0(void* p1, void* p2);   // 0x00000001412707A0
extern void* g_0000000141F67850;   // 0x0000000141F67850
extern void* g_0000000141F67858;   // 0x0000000141F67858

// 0x0000000141271360
void** sub_0000000141271360(void* p1, void** pOut)
{
    sub_00000001412707A0(p1, pOut);
    pOut[0] = g_0000000141F67850;
    pOut[1] = g_0000000141F67858;
    return pOut;
}
